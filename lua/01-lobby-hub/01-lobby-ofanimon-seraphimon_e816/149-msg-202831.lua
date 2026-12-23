-- bML02051.lua
-- First of the two explanations by the Digi-Lab staff member in the lobby (n_digilfm), chosen in bML02050: five pages
-- on where the Digi-Lab is and what it does, namely digivolving and changing the up to three equipped weapon units.
-- Then bML02053 asks whether to return to the choice or end the talk.
mswk202831 = "TALKFONT02/font00/I<115>"
funcOneMessage(mswk202831)
mswk202832 = "TALKFONT02/font00/I<116>"
funcOneMessage(mswk202832)
mswk202833 = "TALKFONT02/font00/I<117>"
funcOneMessage(mswk202833)
mswk202834 = "TALKFONT02/font00/I<118>"
funcOneMessage(mswk202834)
mswk202835 = "TALKFONT02/font00/I<119>"
funcOneMessage(mswk202835)
be:DMsetLua("bML02053.lua")
be:DMrun()
