#ifndef MODELPLACEMENTMODE
#define MODELPLACEMENTMODE

#include <plankton/plankton.hpp>

namespace placement {
  void setPlacementCallbacks();
  void unsetPlacementCallbacks();

  void resetPlacementDistance();
  void updatePlacementPosition();
  void deletePlacedModels();

  void getPlacementColour(plankton::Vec<float, 3>& dest);
  void setPlacementColour(const plankton::Vec<float, 3>& colour);
}

#endif
