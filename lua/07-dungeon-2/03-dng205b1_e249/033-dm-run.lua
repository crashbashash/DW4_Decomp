-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, stores the gate to return to (or that there is none),
-- lets the players vanish one after another and takes the party to the Main Lobby (stagML11).

-- -1 means that no scene is playing but a shop or status window is open. It is closed first.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn 1: a return gate is stored, leading to g_GateStage at entrance g_GatePos. Otherwise the return gate stays
-- closed. Which script sets these globals is not shown here.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The first player vanishes after 40 frames, each further one 20 frames later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- Closes the picture 60 frames after the last player's step: offset is already 20 past it, and 40 more are added.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Waits until no older i_fadewn01 is there, then until the new one has appeared, then until it covers the picture
-- (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of the Main Lobby. In general entrance 3 is the one for coming through the return
-- gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
