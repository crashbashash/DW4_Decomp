-- bML02003.lua
-- First topic of the lobby's save and load staff member (n_digilfm), chosen in bML02002: two pages saying that the
-- game can only be saved with the Save Keeper in the Main Lobby. Then bML02006 asks whether to go back to the topics
-- or end the talk.
mswk201721 = "TALKFONT02/font00/I<7>"
funcOneMessage(mswk201721)
mswk201722 = "TALKFONT02/font00/I<8>"
funcOneMessage(mswk201722)
be:DMsetLua("bML02006.lua")
be:DMrun()
