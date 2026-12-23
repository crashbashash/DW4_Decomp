-- n_digilff_01.lua
-- Talk with the Digi-Lab's attendant (n_digilff, copy 1). The lab is closed during the opening lessons and while flag
-- 409 (quest act in progress) is on. Otherwise bML01004.lua offers to open it; if the speaking player is level 16 or
-- higher, sin_digi.lua runs instead, which can give a new digivolution.

-- Flag 937: the player who is talking is level 16 or higher. It is worked out anew at each talk.
be:FLGset(937, 0)
if be:SYSgetPlayerLevel(g_messPlayerNo) >= 16 then
    be:FLGset(937, 1)
end
-- Flag 1: the lessons at the beginning. The lab is still being checked and cannot be used.
if be:FLGisOn(1) == 1 then
    -- Flag 34: she has introduced the lab once; later talks in the lessons are shorter.
    if be:FLGisOn(34) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10746 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10746)
        mswk10747 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10747)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(34, 1)
    elseif be:FLGisOn(34) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10748 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10748)
        mswk10749 = "TALKFONT02/font00/I<185>"
        funcOneMessage(mswk10749)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After the lessons, player below level 16.
elseif be:FLGisOn(1) == 0 and be:FLGisOn(937) == 0 then
    -- Flag 409 (quest/act in-progress marker): the lab can be used only while it is off; while it is on, she says
    -- that a system error is being checked.
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10750 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10750)
        mswk10751 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10751)
        -- Offers two answers: open the Digi-Lab, or end the talk.
        be:DMsetLua("bML01004.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10752 = "TALKFONT02/font00/I<187>"
        funcOneMessage(mswk10752)
        mswk10753 = "TALKFONT02/font00/I<188>"
        funcOneMessage(mswk10753)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After the lessons, player of level 16 or higher: the same words, but another script follows.
elseif be:FLGisOn(1) == 0 and be:FLGisOn(937) == 1 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10754 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10754)
        mswk10755 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10755)
        -- Gives the player a new digivolution that depends on his Digimon, unless he already has it.
        be:DMsetLua("sin_digi.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10756 = "TALKFONT02/font00/I<187>"
        funcOneMessage(mswk10756)
        mswk10757 = "TALKFONT02/font00/I<188>"
        funcOneMessage(mswk10757)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
