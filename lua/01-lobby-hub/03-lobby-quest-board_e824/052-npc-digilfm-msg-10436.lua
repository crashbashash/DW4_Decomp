-- n_digilfm_00.lua
-- Talk of the n_digilfm copy 0 in the lobby: a longer greeting the first time, a short one afterwards, and then the
-- scene runs bML01002.lua. Flag 24 remembers the first talk during the lessons at the beginning (flag 1), a script
-- global does so later.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(24) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10436 = "TALKFONT02/font00/I<263>"
        funcOneMessage(mswk10436)
        mswk10437 = "TALKFONT02/font00/I<264>"
        funcOneMessage(mswk10437)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
        be:FLGset(24, 1)
    elseif be:FLGisOn(24) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10438 = "TALKFONT02/font00/I<265>"
        funcOneMessage(mswk10438)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    if g_lFLG00 ~= 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10439 = "TALKFONT02/font00/I<263>"
        funcOneMessage(mswk10439)
        mswk10440 = "TALKFONT02/font00/I<264>"
        funcOneMessage(mswk10440)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
        g_lFLG00 = 1
    elseif g_lFLG00 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10441 = "TALKFONT02/font00/I<265>"
        funcOneMessage(mswk10441)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
