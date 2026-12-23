-- bML02047.lua
-- Second of the two explanations by the lobby's staff member for X data and resistances (n_digilff), chosen in
-- bML02045: three pages on the resistances to fire, ice, thunder and darkness, which change only with the equipment,
-- not with the level. Then bML02048 asks whether to return to the choice or end the talk.
mswk202721 = "TALKFONT02/font00/I<110>"
funcOneMessage(mswk202721)
mswk202722 = "TALKFONT02/font00/I<111>"
funcOneMessage(mswk202722)
mswk202723 = "TALKFONT02/font00/I<112>"
funcOneMessage(mswk202723)
be:DMsetLua("bML02048.lua")
be:DMrun()
