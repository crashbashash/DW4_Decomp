-- bML02056.lua
-- Answer to the first topic in the equipment staff member's menu (n_digilff, bML02055) in the lobby: four pages on
-- the Weapon Slot, its three places and where weapon units are equipped. Then bML02060 offers to return to the topics
-- or end the talk.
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
