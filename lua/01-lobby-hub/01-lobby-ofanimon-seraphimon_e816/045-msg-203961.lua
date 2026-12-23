-- bML02099.lua
-- First topic of the armor board staff member (n_digilff) in the lobby, armor boards in general: three pages on the
-- boards for the Armor Slot, those for the Sub Slot, and where to equip them. Presumably chosen in the menu bML02111;
-- then bML02100 offers to go back into the talk or end it.
mswk203961 = "TALKFONT02/font00/I<227>"
funcOneMessage(mswk203961)
mswk203962 = "TALKFONT02/font00/I<228>"
funcOneMessage(mswk203962)
mswk203963 = "TALKFONT02/font00/I<229>"
funcOneMessage(mswk203963)
be:DMsetLua("bML02100.lua")
be:DMrun()
