-- bML02052.lua
-- Second of the two explanations by the Digi-Lab staff member in the lobby (n_digilfm), chosen in bML02050: six pages
-- on digivolving, namely how parameters, level and equipment change, and that a weapon unit the new form can equip is
-- required. Then bML02053 asks whether to return to the choice or end the talk.
mswk202841 = "TALKFONT02/font00/I<120>"
funcOneMessage(mswk202841)
mswk202842 = "TALKFONT02/font00/I<121>"
funcOneMessage(mswk202842)
mswk202843 = "TALKFONT02/font00/I<122>"
funcOneMessage(mswk202843)
mswk202844 = "TALKFONT02/font00/I<123>"
funcOneMessage(mswk202844)
mswk202845 = "TALKFONT02/font00/I<124>"
funcOneMessage(mswk202845)
mswk202846 = "TALKFONT02/font00/I<125>"
funcOneMessage(mswk202846)
be:DMsetLua("bML02053.lua")
be:DMrun()
