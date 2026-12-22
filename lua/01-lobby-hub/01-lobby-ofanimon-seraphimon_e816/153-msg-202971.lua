-- bML02056.lua
-- Part of a talk in the lobby: shows four pages one after the other, each waiting for a button, then continues with
-- the talk script bML02060.
mswk202971 = "TALKFONT02/font00/I<130>"
funcOneMessage(mswk202971)
mswk202972 = "TALKFONT02/font00/I<131>"
funcOneMessage(mswk202972)
mswk202973 = "TALKFONT02/font00/I<132>"
funcOneMessage(mswk202973)
mswk202974 = "TALKFONT02/font00/I<133>"
funcOneMessage(mswk202974)
be:DMsetLua("bML02060.lua")
be:DMrun()
