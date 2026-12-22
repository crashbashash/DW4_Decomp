-- bML02046.lua
-- First of the two explanations offered by the lobby's staff member for X data and resistances: shows three pages,
-- then goes on to the question whether to return to the choice or end the talk.
mswk202711 = "TALKFONT02/font00/I<107>"
funcOneMessage(mswk202711)
mswk202712 = "TALKFONT02/font00/I<108>"
funcOneMessage(mswk202712)
mswk202713 = "TALKFONT02/font00/I<109>"
funcOneMessage(mswk202713)
be:DMsetLua("bML02048.lua")
be:DMrun()
