-- first.lua
-- When the stage begins, plays the entry camera and then returns to the usual one, makes the picture layers visible,
-- lights the dark screen up again and turns the players' input on after half a second.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry", 0)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 0)
be:DMrun()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30")
be:sd("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
