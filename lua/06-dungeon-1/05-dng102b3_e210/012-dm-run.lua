-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, stores the gate to return to if one is active
-- (otherwise none), lets the players vanish one after another and takes them to the Main Lobby (stagML11).

-- -1: no scene is playing, but a shop or status window is open. It is closed, and the scene waits until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers the players' values, the helpful effects
-- too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- With an active gate, the Terminal's return gate in the lobby leads back to it; otherwise that return gate is
-- closed.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Frames until the first player vanishes; each further player follows 20 frames (a third of a second) later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture when a stage is left. It starts to close after the last player has begun to vanish.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until no older cover is there, until the new one has appeared, and until it is fully closed
-- (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of the lobby, the number used for coming back by the return gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
