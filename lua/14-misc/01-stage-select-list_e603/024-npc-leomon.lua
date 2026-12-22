-- n_leomon_00.lua
-- Talk with Leomon in the developers' stage: the player chooses between two answers. On the first, all players leave
-- one after another, the screen fades and the game goes to stage stagML11; the second just ends the talk.
funcOpenMessage("talk", "n_leomon", "レオモン")
mswk80000 = "TALKFONT02/font00/I<84>"
funcOneMessage(mswk80000)
mswk80001 = "TALKFONT02/font01/I<85>"
mswk80002 = "TALKFONT02/font02/I<86>"
funcChoiceMessage(mswk80001, mswk80002)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
funcCloseMessage("talk", "n_leomon", "レオモン", 0, "demo")
local local_0
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
be:DMcase(1)
funcCloseMessage("talk", "n_leomon", "レオモン")
be:DMswtEnd()
be:DMrun()
