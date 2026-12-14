#ifndef INTERNALLIGHTING
#define INTERNALLIGHTING

#include <plankton/plankton.hpp>

extern "C" {
  #include <epoxy/gl.h>
}

#include "../utils/id.hpp"
#include "../visibility.hpp"

//Include public interface
#include "../../include/ammonite/lighting/lighting.hpp" // IWYU pragma: export

namespace AMMONITE_INTERNAL ammonite {
  namespace lighting {
    namespace internal {
      struct LightSource {
        //Position is ignored during rendering when linked to a model
        plankton::Vec<float, 3> position = {0.0f, 0.0f, 0.0f};
        plankton::Vec<float, 3> diffuse = {1.0f, 1.0f, 1.0f};
        plankton::Vec<float, 3> specular = {0.3f, 0.3f, 0.3f};
        float power = 1.0f;
        AmmoniteId lightId = 0;
        AmmoniteId modelId = 0;
        unsigned int lightIndex;
      };

      void unlinkByModel(AmmoniteId modelId);

      void updateLightSources();
      void setLightSourcesChanged();
      void destroyLightSystem();

      LightSource* getLightSourcePtr(AmmoniteId lightId);
    }
  }
}

#endif
