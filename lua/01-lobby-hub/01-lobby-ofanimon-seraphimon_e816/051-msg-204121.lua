-- bML02105.lua
-- Shows five pages of explanation in the talk with the evolution technique staff member in the lobby, then runs
-- bML02106, which offers to repeat them.
mswk204121 = "TALKFONT02/font00/I<236>"
funcOneMessage(mswk204121)
mswk204122 = "TALKFONT02/font00/I<237>"
funcOneMessage(mswk204122)
mswk204123 = "TALKFONT02/font00/I<123>"
funcOneMessage(mswk204123)
mswk204124 = "TALKFONT02/font00/I<124>"
funcOneMessage(mswk204124)
mswk204125 = "TALKFONT02/font00/I<125>"
funcOneMessage(mswk204125)
be:DMsetLua("bML02106.lua")
be:DMrun()
