#include <ctime>
#include <iostream>
#include <string>
#include <string_view>

#include <tangle/tangle.hpp>

#include "engine.hpp"

#include "camera/camera.hpp"
#include "graphics/renderer.hpp"
#include "utils/debug.hpp"
#include "utils/timer.hpp"
#include "window/window.hpp"

#define MACRO_STRING(value) #value
//NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define EXPAND_MACRO_STRING(macro) MACRO_STRING(macro)

namespace ammonite {
  namespace {
#ifdef AMMONITE_DEBUG
    const char* engineName = "Ammonite Engine (DEBUG)";
#else
    const char* engineName = "Ammonite Engine";
#endif
    const char* engineVersion = EXPAND_MACRO_STRING(AMMONITE_VERSION);
    const char* engineCommit = EXPAND_MACRO_STRING(AMMONITE_COMMIT);

    void* threadPool = nullptr;

    ammonite::utils::Timer* engineTimer = nullptr;
    std::time_t engineSeconds = 0;
    std::time_t engineNanoseconds = 0;
  }

  namespace internal {
    void* getThreadPoolInstance() {
      if (threadPool == nullptr) {
        ammoniteInternalDebug << "Requested thread pool instance before creation" << std::endl;
      }

      return threadPool;
    }
  }

  std::string_view getEngineName() {
    return engineName;
  }

  std::string_view getEngineVersion() {
    return engineVersion;
  }

  std::string_view getEngineCommit() {
    return engineCommit;
  }

  bool setupEngine(const std::string& shaderPath, unsigned int width,
                   unsigned int height, const std::string& title) {
    const ammonite::utils::Timer loadTimer;

    //Create a thread pool
    threadPool = tangle::thread::createThreadPoolInstance(0);
    if (threadPool == nullptr) {
      tangle::utils::error << "Failed to create thread pool" << std::endl;
      return false;
    }

    tangle::utils::status << "Created thread pool with " \
                          << tangle::thread::getThreadPoolSize(threadPool) \
                          << " thread(s)" << std::endl;

    if (!title.empty()) {
      if (!ammonite::window::createWindow(width, height, title)) {
        return false;
      }
    } else {
      if (!ammonite::window::createWindow(width, height)) {
        return false;
      }
    }

#ifdef AMMONITE_DEBUG
    ammonite::utils::debug::enableDebug();
#endif

    //Print driver / hardware information
    ammonite::utils::debug::printDriverInfo();

    if (!ammonite::renderer::setup::setupRenderer(shaderPath)) {
      tangle::utils::error << "Failed to initialise renderer" << std::endl;
      ammonite::window::destroyWindow();
      return false;
    }

    //Create the engine's main timer
    engineTimer = new ammonite::utils::Timer;

    tangle::utils::status << "Loaded engine in " << loadTimer.getTime() << "s" << std::endl;
    return true;
  }

  bool setupEngine(const std::string& shaderPath, unsigned int width,
                   unsigned int height) {
    return setupEngine(shaderPath, width, height, "");
  }

  void destroyEngine() {
    tangle::thread::destroyThreadPool(threadPool);
    threadPool = nullptr;

    ammonite::renderer::setup::destroyRenderer();
    ammonite::window::destroyWindow();

    delete engineTimer;
  }

  /*
   - Pause the engine timer
   - The frame time delta set by updateFrameTime() won't include the time
     the engine timer was paused for
   - Use this for long operations that shouldn't be counted in the frame time
  */
  void pauseEngineTime() {
    engineTimer->pause();
  }

  void unpauseEngineTime() {
    engineTimer->unpause();
  }

  bool getEnginePaused() {
    return !engineTimer->isRunning();
  }

  /*
   - Record the current time for use with frame-specific timings internally
   - Reset the timer
  */
  void updateFrameTime() {
    engineTimer->getTime(&engineSeconds, &engineNanoseconds);
    engineTimer->reset();
  }

  /*
   - Get the frame time as of the last call to updateFrameTime()
   - Pointers may be nullptr
  */
  void getFrameTime(std::time_t* seconds, std::time_t* nanoseconds) {
    if (seconds != nullptr) {
      *seconds = engineSeconds;
    }

    if (nanoseconds != nullptr) {
      *nanoseconds = engineNanoseconds;
    }
  }

  //Get the frame time as of the last call to updateFrameTime()
  double getFrameTime() {
    return (double)engineSeconds + ((double)engineNanoseconds / 1000000000.0);
  }

  /*
   - Helper function to call anything that should be done at the start of a frame
     - Update the frame time delta
     - Update the progress of camera paths using this
     - Optionally update the position of the active camera, if it's on a path
  */
  void beginFrame(bool updateActiveCameraPath) {
    updateFrameTime();
    camera::path::updatePathProgress();

    if (updateActiveCameraPath) {
      camera::path::updateActiveCameraOnPath();
    }
  }
}
