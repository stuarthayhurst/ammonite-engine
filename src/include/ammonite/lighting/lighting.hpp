#ifndef AMMONITELIGHTING
#define AMMONITELIGHTING

#include <plankton/plankton.hpp>

#include "../utils/id.hpp"
#include "../visibility.hpp"

namespace AMMONITE_EXPOSED ammonite {
  namespace lighting {
    namespace properties {
      //Per-light getters
      void getPosition(AmmoniteId lightId, plankton::Vec<float, 3>& position);
      void getColour(AmmoniteId lightId, plankton::Vec<float, 3>& colour);
      float getPower(AmmoniteId lightId);

      //Per-light setters
      void setPosition(AmmoniteId lightId, const plankton::Vec<float, 3>& position);
      void setColour(AmmoniteId lightId, const plankton::Vec<float, 3>& colour);
      void setPower(AmmoniteId lightId, float power);

      //Global getters / setters
      void getAmbientLight(plankton::Vec<float, 3>& ambient);
      void setAmbientLight(const plankton::Vec<float, 3>& ambient);
    }

    unsigned int getMaxLightCount();
    unsigned int getLightCount();
    AmmoniteId createLightSource();
    void deleteLightSource(AmmoniteId lightId);

    void linkModel(AmmoniteId lightId, AmmoniteId modelId);
    void unlinkModel(AmmoniteId lightId);
  }
}

#endif
