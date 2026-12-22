-- bML02020.lua
-- Shows two pages of a talk in the lobby, each waiting for a button; then the scene continues the talk with bML02024.
mswk202131 = "TALKFONT02/font00/I<48>"
funcOneMessage(mswk202131)
mswk202132 = "TALKFONT02/font00/I<49>"
funcOneMessage(mswk202132)
be:DMsetLua("bML02024.lua")
be:DMrun()
