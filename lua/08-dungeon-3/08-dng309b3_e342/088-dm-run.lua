-- gatedisc.lua
-- Runs when the Gate Disk is used: stores this stage's gate as the way back if the security gate is on, or none if it
-- is off. Then the players vanish one after another, the picture fades and the game goes to stage stagML11, the Main
-- Lobby.

-- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it is
-- gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
-- Players and enemies stand still; poison, sleep and all raised or lowered values of the players end.
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- Only if g_GateOn is 1 is a way back stored: the stage and entrance in g_GateStage and g_GatePos. All three are set
-- by funcSecurityGate in the function library.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- g_GateOn is not 1: the return gate of the Terminal is closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Delay in frames: the first player vanishes after 40, each further one 20 later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture; SQ_STCHANGE01 is its closing.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: as long as an i_fadewn01 is still there, then until the new one has appeared, then until it plays
-- SQ_STCHANGELP, which means the picture is fully covered.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for coming back by the gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
