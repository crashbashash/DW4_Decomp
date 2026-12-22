-- bML02009.lua
-- First of the two explanations by the lobby's gate staff member (n_digilfm), three pages long; then the scene runs
-- bML02011, which asks whether to return to the topics.
mswk201851 = "TALKFONT02/font00/I<17>"
funcOneMessage(mswk201851)
mswk201852 = "TALKFONT02/font00/I<18>"
funcOneMessage(mswk201852)
mswk201853 = "TALKFONT02/font00/I<19>"
funcOneMessage(mswk201853)
be:DMsetLua("bML02011.lua")
be:DMrun()
