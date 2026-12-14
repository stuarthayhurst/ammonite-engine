#include <plankton/plankton.hpp>

#include "models.hpp"

#include "../lighting/lighting.hpp"
#include "../utils/id.hpp"

/*
 - Modify / query the position, scale or rotation of a model by ID
*/

namespace ammonite {
  namespace models {
    namespace internal {
      void calcModelMatrices(PositionData* const positionData) {
        //Recalculate the model matrix when a component changes
        plankton::Mat<float, 4> rotationScaleMatrix = {{0}};
        plankton::multiply(positionData->rotationMatrix, positionData->scaleMatrix,
                           rotationScaleMatrix);
        plankton::multiply(positionData->translationMatrix, rotationScaleMatrix,
                           positionData->modelMatrix);

        //Normal matrix
        plankton::Mat<float, 4> inverseModelMatrix = {{0}};
        plankton::transpose(plankton::inverse(positionData->modelMatrix, inverseModelMatrix));
        plankton::copy(inverseModelMatrix, positionData->normalMatrix);
      }
    }

    //Return position, scale and rotation of a model
    namespace position {
      void getPosition(AmmoniteId modelId, plankton::Vec<float, 3>& position) {
        //Get the model and check it exists
        const internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          plankton::set(position, 0.0f);
          return;
        }

        const plankton::Vec<float, 4> origin = {0.0f, 0.0f, 0.0f, 1.0f};
        plankton::Vec<float, 4> rawPosition = {0};
        plankton::multiply(modelInfo->positionData.translationMatrix, origin, rawPosition);
        plankton::copy(rawPosition, position);
      }

      void getScale(AmmoniteId modelId, plankton::Vec<float, 3>& scale) {
        //Get the model and check it exists
        const internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          plankton::set(scale, 0.0f);
          return;
        }

        const plankton::Vec<float, 4> ones = {1.0f, 1.0f, 1.0f, 1.0f};
        plankton::Vec<float, 4> rawScale = {0};
        plankton::multiply(modelInfo->positionData.scaleMatrix, ones, rawScale);
        plankton::copy(rawScale, scale);
      }

      //Return rotation, in radians
      void getRotation(AmmoniteId modelId, plankton::Vec<float, 3>& rotation) {
        //Get the model and check it exists
        const internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          plankton::set(rotation, 0.0f);
          return;
        }

        plankton::toEuler(modelInfo->positionData.rotationQuat, rotation);
      }
    }

    //Set absolute position, scale and rotation of models
    namespace position {
      void setPosition(AmmoniteId modelId, const plankton::Vec<float, 3>& position) {
        //Get the model and check it exists
        internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          return;
        }

        //Set the position
        plankton::Mat<float, 4> identityMat = {{0}};
        plankton::translate(plankton::identity(identityMat), position,
                            modelInfo->positionData.translationMatrix);

        if (modelInfo->lightEmitterId != 0) {
          ammonite::lighting::internal::setLightSourcesChanged();
        }

        //Recalculate model and normal matrices
        calcModelMatrices(&modelInfo->positionData);
      }

      void setScale(AmmoniteId modelId, const plankton::Vec<float, 3>& scale) {
        //Get the model and check it exists
        internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          return;
        }

        //Set the scale
        plankton::Mat<float, 4> identityMat = {{0}};
        plankton::scale(plankton::identity(identityMat), scale,
                        modelInfo->positionData.scaleMatrix);

        if (modelInfo->lightEmitterId != 0) {
          ammonite::lighting::internal::setLightSourcesChanged();
        }

        //Recalculate model and normal matrices
        calcModelMatrices(&modelInfo->positionData);
      }

      void setScale(AmmoniteId modelId, float scaleMultiplier) {
        const plankton::Vec<float, 3> scale = {scaleMultiplier, scaleMultiplier, scaleMultiplier};
        setScale(modelId, scale);
      }

      //Rotation, in radians
      void setRotation(AmmoniteId modelId, const plankton::Vec<float, 3>& rotation) {
        //Get the model and check it exists
        internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          return;
        }

        //Set the rotation
        plankton::fromEuler(modelInfo->positionData.rotationQuat, rotation);
        plankton::toMatrix(modelInfo->positionData.rotationQuat,
                           modelInfo->positionData.rotationMatrix);

        if (modelInfo->lightEmitterId != 0) {
          ammonite::lighting::internal::setLightSourcesChanged();
        }

        //Recalculate model and normal matrices
        calcModelMatrices(&modelInfo->positionData);
      }
    }

    //Translate, scale and rotate models
    namespace position {
      void translateModel(AmmoniteId modelId, const plankton::Vec<float, 3>& translation) {
        //Get the model and check it exists
        internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          return;
        }

        //Translate the matrix
        plankton::translate(modelInfo->positionData.translationMatrix, translation);

        if (modelInfo->lightEmitterId != 0) {
          ammonite::lighting::internal::setLightSourcesChanged();
        }

        //Recalculate model and normal matrices
        calcModelMatrices(&modelInfo->positionData);
      }

      void scaleModel(AmmoniteId modelId, const plankton::Vec<float, 3>& scale) {
        //Get the model and check it exists
        internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          return;
        }

        //Scale the matrix
        plankton::scale(modelInfo->positionData.scaleMatrix, scale);

        if (modelInfo->lightEmitterId != 0) {
          ammonite::lighting::internal::setLightSourcesChanged();
        }

        //Recalculate model and normal matrices
        calcModelMatrices(&modelInfo->positionData);
      }

      void scaleModel(AmmoniteId modelId, float scaleMultiplier) {
        const plankton::Vec<float, 3> scale = {scaleMultiplier, scaleMultiplier, scaleMultiplier};
        scaleModel(modelId, scale);
      }

      //Rotation, in radians
      void rotateModel(AmmoniteId modelId, const plankton::Vec<float, 3>& rotation) {
        //Get the model and check it exists
        internal::ModelInfo* const modelInfo = internal::getModelPtr(modelId);
        if (modelInfo == nullptr) {
          return;
        }

        //Rotate the matrix
        plankton::Quat<float> newRotation = {{0}};
        plankton::fromEuler(newRotation, rotation);
        plankton::multiply(newRotation, modelInfo->positionData.rotationQuat,
                           modelInfo->positionData.rotationQuat);
        plankton::toMatrix(modelInfo->positionData.rotationQuat,
                           modelInfo->positionData.rotationMatrix);

        if (modelInfo->lightEmitterId != 0) {
          ammonite::lighting::internal::setLightSourcesChanged();
        }

        //Recalculate model and normal matrices
        calcModelMatrices(&modelInfo->positionData);
      }
    }
  }
}
