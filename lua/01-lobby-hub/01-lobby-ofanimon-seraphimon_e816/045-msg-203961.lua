-- bML02099.lua
-- An explanation by the armor board staff member (n_digilff) in the lobby: shows three pages of text one after the
-- other, then goes on to the question whether to continue.
mswk203961 = "TALKFONT02/font00/I<227>"
funcOneMessage(mswk203961)
mswk203962 = "TALKFONT02/font00/I<228>"
funcOneMessage(mswk203962)
mswk203963 = "TALKFONT02/font00/I<229>"
funcOneMessage(mswk203963)
be:DMsetLua("bML02100.lua")
be:DMrun()
