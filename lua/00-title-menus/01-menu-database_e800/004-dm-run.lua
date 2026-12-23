-- gatedisc.lua
-- Runs when the Gate Disk is used: the players vanish one after another and the game goes to stage stagML11, to the
-- entrance for those who come back by the gate. If this stage's gate pad is switched on, its stage and position are
-- stored as the place the Terminal's return gate leads to; otherwise that gate is closed.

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
-- g_GateOn: this stage's gate pad is switched on. The stored stage and position are where the Terminal's return gate
-- later leads; "GateOff" and -1 close it.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Delay in frames (60 are a second): the first player vanishes after 40, each further one 20 later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture. The scene waits until it is there and fully closed (SQ_STCHANGELP), then changes the
-- stage.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for coming back by the return gate. Which place stagML11 is cannot be seen from this stage's
-- scripts.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
