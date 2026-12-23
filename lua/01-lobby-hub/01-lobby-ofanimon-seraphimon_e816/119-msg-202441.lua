-- bML02035.lua
-- Explanation of MP by the lobby's level, HP and MP staff member (n_digilfm), one of the four topics of bML02031: two
-- pages on the MP that techniques use up and the ways to recover it. Then bML02036 asks whether to go back to the
-- topics or end the talk.
mswk202441 = "TALKFONT02/font00/I<82>"
funcOneMessage(mswk202441)
mswk202442 = "TALKFONT02/font00/I<83>"
funcOneMessage(mswk202442)
be:DMsetLua("bML02036.lua")
be:DMrun()
