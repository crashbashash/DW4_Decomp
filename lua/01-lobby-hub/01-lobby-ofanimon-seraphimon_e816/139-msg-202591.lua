-- bML02041.lua
-- Third of the four explanations by the lobby's basic parameter staff member (n_digilff), chosen in bML02038: five
-- pages on Wisdom, which strengthens MP techniques, and Spirit, which lowers damage from ranged attacks, and how to
-- increase both. Then the scene runs bML02043, which asks whether to return to the topics or end the talk.
mswk202591 = "TALKFONT02/font00/I<96>"
funcOneMessage(mswk202591)
mswk202592 = "TALKFONT02/font00/I<97>"
funcOneMessage(mswk202592)
mswk202593 = "TALKFONT02/font00/I<98>"
funcOneMessage(mswk202593)
mswk202594 = "TALKFONT02/font00/I<99>"
funcOneMessage(mswk202594)
mswk202595 = "TALKFONT02/font00/I<100>"
funcOneMessage(mswk202595)
be:DMsetLua("bML02043.lua")
be:DMrun()
