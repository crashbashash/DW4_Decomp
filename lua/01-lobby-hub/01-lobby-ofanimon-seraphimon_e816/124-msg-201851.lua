-- bML02009.lua
-- First topic of the lobby's gate staff member (n_digilfm), chosen in bML02008, going to a different server: three
-- pages on the gate in the Terminal Area, which all team members must enter, the last one choosing the destination.
-- Then bML02011 asks whether to return to the topics or end the talk.
mswk201851 = "TALKFONT02/font00/I<17>"
funcOneMessage(mswk201851)
mswk201852 = "TALKFONT02/font00/I<18>"
funcOneMessage(mswk201852)
mswk201853 = "TALKFONT02/font00/I<19>"
funcOneMessage(mswk201853)
be:DMsetLua("bML02011.lua")
be:DMrun()
