-- bML02005.lua
-- Explanation of loading by the lobby's save and load staff member (n_digilfm), one of the three topics of bML02002:
-- three pages on starting from saved data at the Title Screen and calling the saved Digimon, who appears in the
-- Terminal Area. Then bML02006 asks whether to go back to the topics or end the talk.
mswk201741 = "TALKFONT02/font00/I<11>"
funcOneMessage(mswk201741)
mswk201742 = "TALKFONT02/font00/I<12>"
funcOneMessage(mswk201742)
mswk201743 = "TALKFONT02/font00/I<13>"
funcOneMessage(mswk201743)
be:DMsetLua("bML02006.lua")
be:DMrun()
