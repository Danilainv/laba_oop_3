#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

#include "GameField.h"
#include "Base.h"
#include "GameFacade.h"
#include "Commands.h"
#include "CommandHendler.h"

#include "KnightCreator.h"
#include "LightArcherCreator.h"
#include "ValkyrieCreator.h"
#include "PriestCreator.h"

#include "PlainTerrain.h"
#include "ForestTerrain.h"
#include "SwampTerrain.h"
#include "MountainTerrain.h"

#include "GoldChest.h"
#include "Trap.h"
#include "AltarOfPower.h"
#include "EnergySource.h"

#include "NeutralObjectsOperators.h"


int main() {

    GameField field(10, 10, 10);
    Base base = Base(500, 20, 3, 100, 50, 10);

    GameFacade facade(field, base);

    GameField copy = field;


    Sleep(100000);
    return 0;
}

