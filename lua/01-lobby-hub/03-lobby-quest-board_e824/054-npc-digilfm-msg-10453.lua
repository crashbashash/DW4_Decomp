-- n_digilfm_02.lua
-- Talk with the item researcher (n_digilfm, copy 2), who identifies unknown items; started when a player hits him.
-- During the lessons at the beginning (flag 1) he only introduces himself; afterwards bML01006.lua asks whether to
-- open the connoisseur's service window.

-- Lessons at the beginning: the talk ends without offering the service. Flag 26 remembers that he has introduced
-- himself.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(26) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10453 = "TALKFONT02/font00/I<274>"
        funcOneMessage(mswk10453)
        mswk10454 = "TALKFONT02/font00/I<275>"
        funcOneMessage(mswk10454)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(26, 1)
    elseif be:FLGisOn(26) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10455 = "TALKFONT02/font00/I<276>"
        funcOneMessage(mswk10455)
        mswk10456 = "TALKFONT02/font00/I<275>"
        funcOneMessage(mswk10456)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After the lessons the global g_lFLG02 remembers the introduction, so it returns on each new visit to the lobby.
elseif be:FLGisOn(1) == 0 then
    if g_lFLG02 ~= 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10457 = "TALKFONT02/font00/I<274>"
        funcOneMessage(mswk10457)
        mswk10458 = "TALKFONT02/font00/I<277>"
        funcOneMessage(mswk10458)
        -- Offers two answers: open the connoisseur's window (connoisseur.lua) or end the talk.
        be:DMsetLua("bML01006.lua")
        be:DMrun()
        g_lFLG02 = 1
    elseif g_lFLG02 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10459 = "TALKFONT02/font00/I<278>"
        funcOneMessage(mswk10459)
        be:DMsetLua("bML01006.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
