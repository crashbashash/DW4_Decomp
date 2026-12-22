-- first.lua
-- Runs when the stage begins: plays the entry camera, then returns to the usual one, opens the card window (CARD) of
-- the shop and status menus, makes the layers visible and turns the players' input on after 30 frames.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry", 0)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 0)
be:DMrun()
be:sd("SUBWND", nil, 0, "GENERATE", "CARD/I<0>", 10)
funcFirstLayerSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
be:sd("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
