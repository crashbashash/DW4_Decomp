-- bML02010.lua
-- Second topic of the lobby's gate staff member (n_digilfm), chosen in bML02008, coming back from a different server:
-- five pages on the Gate Disk and on the Emergency Gate, which leads back to a Security Hole once. Then bML02011 asks
-- whether to return to the topics or end the talk.
mswk201861 = "TALKFONT02/font00/I<20>"
funcOneMessage(mswk201861)
mswk201862 = "TALKFONT02/font00/I<21>"
funcOneMessage(mswk201862)
mswk201863 = "TALKFONT02/font00/I<22>"
funcOneMessage(mswk201863)
mswk201864 = "TALKFONT02/font00/I<23>"
funcOneMessage(mswk201864)
mswk201865 = "TALKFONT02/font00/I<24>"
funcOneMessage(mswk201865)
be:DMsetLua("bML02011.lua")
be:DMrun()
