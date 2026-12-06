#ifndef SIEGELAB_LIBRARY_CAGE_BLOCK_H_
#define SIEGELAB_LIBRARY_CAGE_BLOCK_H_

#include "dependencies.h"
#include "Block.h"

// La cage : une seule boite fixe (pas de barreaux, pas d'oiseau simule).
// Masse et inertie infinies : elle ne bouge jamais et ne tombe pas.
class CageBlock : public Block
{
 public:
  // Vitesse d'impact minimale pour la casser (enonce M8).
  static constexpr cyclone::real kBreakThreshold = 3.0f;

  void configurePhysics() override;
};

#endif  // SIEGELAB_LIBRARY_CAGE_BLOCK_H_
