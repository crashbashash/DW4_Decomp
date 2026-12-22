-- n_digilff_01.lua
-- Talk with a lobby character (n_digilff) who only talks during the opening lessons or while flag 409 (quest/act in
-- progress) is set. Otherwise she leads on to bML01004, or to sin_digi if the speaking player is level 16 or higher
-- (flag 937).
be:FLGset(937, 0)
if be:SYSgetPlayerLevel(g_messPlayerNo) >= 16 then
    be:FLGset(937, 1)
end
if be:FLGisOn(1) == 1 then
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
elseif be:FLGisOn(1) == 0 and be:FLGisOn(937) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10750 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10750)
        mswk10751 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10751)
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
elseif be:FLGisOn(1) == 0 and be:FLGisOn(937) == 1 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10754 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10754)
        mswk10755 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10755)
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
