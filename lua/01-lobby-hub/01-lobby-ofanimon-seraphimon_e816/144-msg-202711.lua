-- bML02046.lua
-- First of the two explanations by the lobby's staff member for X data and resistances (n_digilff), chosen in
-- bML02045: three pages on X data, which is collected on the outside servers and spent at the X Data Keeper on
-- ability chips or parameters. Then bML02048 asks whether to return to the choice or end the talk.
mswk202711 = "TALKFONT02/font00/I<107>"
funcOneMessage(mswk202711)
mswk202712 = "TALKFONT02/font00/I<108>"
funcOneMessage(mswk202712)
mswk202713 = "TALKFONT02/font00/I<109>"
funcOneMessage(mswk202713)
be:DMsetLua("bML02048.lua")
be:DMrun()
