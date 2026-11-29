#ifndef CAGE_BLOCK_H
#define CAGE_BLOCK_H

#include "Block.h"

class CageBlock : public Block
{
public:
	void configurePhysics() override;
};

#endif  