-- bML02108.lua
-- Answer to the second topic in the weapon unit staff member's menu (bML02107): the three weapon units a Digimon
-- starts with, and which of them is equipped first. Then bML02097 asks whether to go back into the talk or end it.
mswk204221 = "TALKFONT02/font00/I<242>"
funcOneMessage(mswk204221)
be:DMsetLua("bML02097.lua")
be:DMrun()
