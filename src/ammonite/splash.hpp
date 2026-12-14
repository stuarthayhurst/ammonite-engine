#ifndef INTERNALSPLASH
#define INTERNALSPLASH

#include <plankton/plankton.hpp>

#include "utils/id.hpp"
#include "visibility.hpp"

//Include public interface
#include "../include/ammonite/splash.hpp" // IWYU pragma: export

namespace AMMONITE_INTERNAL ammonite {
  namespace splash {
    namespace internal {
      struct SplashScreen {
        float progress = 0.0f;
        float width = 0.85f;
        float height = 0.04f;
        float heightOffset = 0.86f;
        plankton::Vec<float, 3> backgroundColour = {1.0f, 1.0f, 1.0f};
        plankton::Vec<float, 3> trackColour = {0.7f, 0.7f, 0.7f};
        plankton::Vec<float, 3> progressColour = {0.0f, 0.6f, 0.8f};
      };

      SplashScreen* getSplashScreenPtr(AmmoniteId splashScreenId);
    }
  }
}

#endif
