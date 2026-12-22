-- bML01044.lua
-- Shows one page of the talk with n_digilfm after the second answer in bML01042.lua, then runs quest07.lua, which is
-- empty in this stage.
mswk201291 = "TALKFONT02/font00/I<68>"
funcOneMessage(mswk201291)
be:DMsetLua("quest07.lua")
be:DMrun()
