#include <plankton/plankton.hpp>

#include "lighting.hpp"

#include "../utils/id.hpp"

namespace ammonite {
  namespace lighting {
    namespace properties {
      namespace {
        //Default ambient light
        plankton::Vec<float, 3> ambientLight {0.0f, 0.0f, 0.0f};
      }

      void setAmbientLight(const plankton::Vec<float, 3>& ambient) {
        plankton::copy(ambient, ambientLight);
      }

      void getAmbientLight(plankton::Vec<float, 3>& ambient) {
        plankton::copy(ambientLight, ambient);
      }

      /*
       - Returned position will be the internal light position,
         not necessarily where it's being rendered
       - This only matters when the light is linked to a model
      */
      void getPosition(AmmoniteId lightId, plankton::Vec<float, 3>& position) {
        const internal::LightSource* const lightSource = lighting::internal::getLightSourcePtr(lightId);
        if (lightSource == nullptr) {
          plankton::set(position, 0.0f);
          return;
        }

        plankton::copy(lightSource->position, position);
      }

      void getColour(AmmoniteId lightId, plankton::Vec<float, 3>& colour) {
        const internal::LightSource* const lightSource = lighting::internal::getLightSourcePtr(lightId);
        if (lightSource == nullptr) {
          plankton::set(colour, 0.0f);
          return;
        }

        plankton::copy(lightSource->diffuse, colour);
      }

      float getPower(AmmoniteId lightId) {
        const internal::LightSource* const lightSource = lighting::internal::getLightSourcePtr(lightId);
        if (lightSource == nullptr) {
          return 0.0f;
        }

        return lightSource->power;
      }

      //Changes to light positions are recorded but not rendered while linked to a model
      void setPosition(AmmoniteId lightId, const plankton::Vec<float, 3>& position) {
        internal::LightSource* const lightSource = lighting::internal::getLightSourcePtr(lightId);
        if (lightSource != nullptr) {
          plankton::copy(position, lightSource->position);
          lighting::internal::setLightSourcesChanged();
        }
      }

      void setColour(AmmoniteId lightId, const plankton::Vec<float, 3>& colour) {
        internal::LightSource* const lightSource = lighting::internal::getLightSourcePtr(lightId);
        if (lightSource != nullptr) {
          plankton::copy(colour, lightSource->diffuse);
          lighting::internal::setLightSourcesChanged();
        }
      }

      void setPower(AmmoniteId lightId, float power) {
        internal::LightSource* const lightSource = lighting::internal::getLightSourcePtr(lightId);
        if (lightSource != nullptr) {
          lightSource->power = power;
          lighting::internal::setLightSourcesChanged();
        }
      }
    }
  }
}
