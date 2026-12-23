-- bML02020.lua
-- First topic of the folder staff member (n_digilfm) in the lobby, chosen in the list of bML02019: two pages on what
-- the Device Folder holds and that its room is limited. Then bML02024 asks whether to return to the topics or end the
-- talk.
mswk202131 = "TALKFONT02/font00/I<48>"
funcOneMessage(mswk202131)
mswk202132 = "TALKFONT02/font00/I<49>"
funcOneMessage(mswk202132)
be:DMsetLua("bML02024.lua")
be:DMrun()
