-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, stores the gate to return to (or that there is none),
-- lets the players vanish one after another and takes them to the Main Lobby (stagML11).

-- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it is
-- gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers the players' values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- With g_GateOn at 1 the Terminal's return gate will lead to g_GateStage, entrance g_GatePos; otherwise it is closed.
-- Where these globals are set is not known from this script.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Delay in frames (60 a second): the first player vanishes after 40, each further one 20 later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The model that covers the picture when a stage is left; it begins to close 40 frames after the last step of the
-- count.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until no earlier copy of the cover is there, until the new one has appeared, and until it has closed
-- completely.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for coming back by the return gate; stagML11 is the Main Lobby.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
