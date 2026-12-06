#include "dependencies.h"
#include "CageBlock.h"

namespace
{

constexpr std::uint32_t kCageColor = 0x8B5A2BFF;  // brun
constexpr cyclone::real kNominalMass = 1.0f;      // remplacee par l'infini

}  // namespace

// Position (3,6 ; 0,65 ; 0) et taille 0,7 x 1,3 x 1,0 m (enonce M8),
// puis masse et inertie inverses a 0 : la cage devient immobile.
void CageBlock::configurePhysics()
{
  configureBox({cyclone::Vector3(0.35f, 0.65f, 0.5f),
                cyclone::Vector3(3.6f, 0.65f, 0.0f), kNominalMass,
                kCageColor});
  body().setInverseMass(0.0f);
  body().setInverseInertiaTensor(cyclone::Matrix3());
  body().setAcceleration(cyclone::Vector3(0.0f, 0.0f, 0.0f));
  body().calculateDerivedData();
}
