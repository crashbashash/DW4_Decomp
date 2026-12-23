-- n_digilfm_01.lua
-- Talk with the Digi-Elf who studies X Data (n_digilfm, copy 1), started when a player hits him. During the lessons
-- at the beginning (flag 1) he only explains that X Data powers up Digimon and some Ability Chips; afterwards
-- bML01003.lua asks whether to open the X-Data shop.

-- Lessons at the beginning: the talk ends without offering the shop. Flag 25 remembers that he has introduced
-- himself.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(25) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10442 = "TALKFONT02/font00/I<266>"
        funcOneMessage(mswk10442)
        mswk10443 = "TALKFONT02/font00/I<267>"
        funcOneMessage(mswk10443)
        mswk10444 = "TALKFONT02/font00/I<268>"
        funcOneMessage(mswk10444)
        mswk10445 = "TALKFONT02/font00/I<269>"
        funcOneMessage(mswk10445)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(25, 1)
    elseif be:FLGisOn(25) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10446 = "TALKFONT02/font00/I<270>"
        funcOneMessage(mswk10446)
        mswk10447 = "TALKFONT02/font00/I<269>"
        funcOneMessage(mswk10447)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After the lessons the global g_lFLG01 remembers the introduction, so it returns on each new visit to the lobby.
elseif be:FLGisOn(1) == 0 then
    if g_lFLG01 ~= 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10448 = "TALKFONT02/font00/I<266>"
        funcOneMessage(mswk10448)
        mswk10449 = "TALKFONT02/font00/I<267>"
        funcOneMessage(mswk10449)
        mswk10450 = "TALKFONT02/font00/I<271>"
        funcOneMessage(mswk10450)
        mswk10451 = "TALKFONT02/font00/I<272>"
        funcOneMessage(mswk10451)
        -- Offers two answers: open the X-Data shop window (xdatashop.lua) or end the talk.
        be:DMsetLua("bML01003.lua")
        be:DMrun()
        g_lFLG01 = 1
    elseif g_lFLG01 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10452 = "TALKFONT02/font00/I<273>"
        funcOneMessage(mswk10452)
        be:DMsetLua("bML01003.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
