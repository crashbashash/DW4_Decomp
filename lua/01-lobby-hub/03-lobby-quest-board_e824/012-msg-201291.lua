-- bML01044.lua
-- Runs when the player does not want to hear the rules of the Item Road in bML01042.lua: the Digi-Elf (n_digilfm)
-- says that he opens the gate to the outside world. Then quest07.lua should start quest 7, but it is empty in this
-- stage, so nothing starts and the talk window is not closed here.
mswk201291 = "TALKFONT02/font00/I<68>"
funcOneMessage(mswk201291)
be:DMsetLua("quest07.lua")
be:DMrun()
