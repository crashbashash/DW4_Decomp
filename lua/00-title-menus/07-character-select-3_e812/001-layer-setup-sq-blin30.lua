-- first.lua
-- Runs when the stage begins: plays the entry camera scene and then sets the usual camera, makes all picture layers
-- visible, lightens the dark screen and switches the players' input on.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry", 0)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 0)
be:DMrun()
be:sd("LOADCTRL2", NULL, 0, "GENERATE")
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30")
be:sd("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
