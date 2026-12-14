#ifndef AMMONITESPLASH
#define AMMONITESPLASH

#include <plankton/plankton.hpp>

#include "utils/id.hpp"
#include "visibility.hpp"

namespace AMMONITE_EXPOSED ammonite {
  namespace splash {
    AmmoniteId createSplashScreen();
    void deleteSplashScreen(AmmoniteId targetScreenId);
    void setActiveSplashScreen(AmmoniteId targetScreenId);
    AmmoniteId getActiveSplashScreenId();

    void setSplashScreenProgress(AmmoniteId targetScreenId, float progress);
    void setSplashScreenGeometry(AmmoniteId targetScreenId, float width,
                                 float height, float heightOffset);
    void setSplashScreenColours(AmmoniteId targetScreenId,
                                const plankton::Vec<float, 3>& backgroundColour,
                                const plankton::Vec<float, 3>& trackColour,
                                const plankton::Vec<float, 3>& progressColour);
  }
}

#endif
