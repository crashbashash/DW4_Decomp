-- bML02096.lua
-- First topic of the weapon unit staff member (n_digilfm) in the lobby, weapon units in general: six pages on
-- one-handed and two-handed weapons, the three places of the Weapon Slot, and equipping at the Digi-Lab. Presumably
-- chosen in the menu bML02107; then bML02097 offers to go back into the talk or end it.
mswk203881 = "TALKFONT02/font00/I<219>"
funcOneMessage(mswk203881)
mswk203882 = "TALKFONT02/font00/I<220>"
funcOneMessage(mswk203882)
mswk203883 = "TALKFONT02/font00/I<221>"
funcOneMessage(mswk203883)
mswk203884 = "TALKFONT02/font00/I<222>"
funcOneMessage(mswk203884)
mswk203885 = "TALKFONT02/font00/I<223>"
funcOneMessage(mswk203885)
mswk203886 = "TALKFONT02/font00/I<224>"
funcOneMessage(mswk203886)
be:DMsetLua("bML02097.lua")
be:DMrun()
