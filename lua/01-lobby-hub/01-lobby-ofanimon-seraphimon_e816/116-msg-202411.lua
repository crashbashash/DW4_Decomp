-- bML02032.lua
-- First topic of the lobby's staff member for level, HP and MP (n_digilfm), chosen in bML02031: three pages on the
-- parameters in the Status Screen and how to raise them. Then bML02036 asks whether to go back to the topics or end
-- the talk.
mswk202411 = "TALKFONT02/font00/I<69>"
funcOneMessage(mswk202411)
mswk202412 = "TALKFONT02/font00/I<70>"
funcOneMessage(mswk202412)
mswk202413 = "TALKFONT02/font00/I<71>"
funcOneMessage(mswk202413)
be:DMsetLua("bML02036.lua")
be:DMrun()
