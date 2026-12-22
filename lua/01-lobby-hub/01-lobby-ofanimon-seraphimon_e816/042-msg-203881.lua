-- bML02096.lua
-- An explanation by the weapon unit staff member (n_digilfm) in the lobby: shows six pages of text one after the
-- other, then goes on to the question whether to continue.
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
