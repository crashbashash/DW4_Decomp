-- bML02004.lua
-- Second topic of the lobby's save and load staff member (n_digilfm), chosen in bML02002: two pages on the four save
-- boxes of a game file and on overwriting a used box. Then bML02006 asks whether to go back to the topics or end the
-- talk.
mswk201731 = "TALKFONT02/font00/I<9>"
funcOneMessage(mswk201731)
mswk201732 = "TALKFONT02/font00/I<10>"
funcOneMessage(mswk201732)
be:DMsetLua("bML02006.lua")
be:DMrun()
