-- n_digilff_00.lua
-- Talk with a lobby character (n_digilff) that leads on to the script bML01005, with a longer greeting the first
-- time. Once the opening lessons are over and flag 572 (quest board chain progress 1) is set, she only talks.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(30) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10738 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk10738)
        mswk10739 = "TALKFONT02/font00/I<178>"
        funcOneMessage(mswk10739)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        be:FLGset(30, 1)
    elseif be:FLGisOn(30) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10740 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10740)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    if be:FLGisOn(572) == 0 and g_lFLG06 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10741 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk10741)
        mswk10742 = "TALKFONT02/font00/I<178>"
        funcOneMessage(mswk10742)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        g_lFLG06 = 1
    elseif be:FLGisOn(572) == 0 and g_lFLG06 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10743 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10743)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    elseif be:FLGisOn(572) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10744 = "TALKFONT02/font00/I<180>"
        funcOneMessage(mswk10744)
        mswk10745 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10745)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
