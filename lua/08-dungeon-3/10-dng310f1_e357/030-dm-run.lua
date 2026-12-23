-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, sets the return gate to the stage and entrance in
-- g_GateStage and g_GatePos if g_GateOn is 1 (otherwise closes it), then lets the players vanish one after another
-- and takes them to the Main Lobby (stagML11).

-- -1 means that no scene is playing but a shop or status window is open. It is closed, and the scene waits until it
-- is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends all states of the players: sleep, stun, bind, poison and all raised or lowered values, the helpful ones too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateStage and g_GatePos are the stage and entrance the Terminal's return gate will lead to. g_GateOn is set by
-- func.lua; where the other two are set is not shown here.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No way back: the return gate is closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Frames to wait: the first player vanishes after 40, each further one 20 frames after the one before.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The picture begins to close 60 frames after the last player's SQ_EXIT: offset has already grown by 20 after him,
-- and 40 more are added.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Waits until an older fade model is gone, then until the new one is there, then until it plays SQ_STCHANGELP, that
-- is, until the picture is fully covered.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for arriving by gate, not the usual entrance 0.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
