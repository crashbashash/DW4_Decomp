-- n_digilfm_11.lua
-- Talk with Digi-Elf (n_digilfm) number 11, who is in the lobby only once flag 97 (valley river event) is on. He
-- thanks the party, then reports energy gathering in Dry Land: once from level 16 of player 1, twice from 46, three
-- times from 76. Flags 368 to 370, set outside this stage, end the reports one by one. Each report sets flag 63; no
-- script of this stage asks for it.

-- Flags 908, 909 and 910 are worked out anew at each talk: player 1 has at least level 16, 46, 76.
be:FLGset(908, 0)
if be:SYSgetPlayerLevel(0) >= 16 then
    be:FLGset(908, 1)
end
be:FLGset(909, 0)
if be:SYSgetPlayerLevel(0) >= 46 then
    be:FLGset(909, 1)
end
be:FLGset(910, 0)
if be:SYSgetPlayerLevel(0) >= 76 then
    be:FLGset(910, 1)
end
-- Below level 16, main story (flag 86) not cleared: thanks for being saved and a hint about the Legendary Coliseum.
if be:FLGisOn(97) == 1 and be:FLGisOn(908) == 0 and be:FLGisOn(86) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10691 = "TALKFONT02/font00/I<401>"
        funcOneMessage(mswk10691)
        mswk10692 = "TALKFONT02/font00/I<402>"
        funcOneMessage(mswk10692)
        mswk10693 = "TALKFONT02/font00/I<403>"
        funcOneMessage(mswk10693)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 16 to 45, before the end of the main story: only one report, which flag 368 ends.
elseif be:FLGisOn(97) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(86) == 0 then
    if be:FLGisOn(368) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10694 = "TALKFONT02/font00/I<404>"
        funcOneMessage(mswk10694)
        mswk10695 = "TALKFONT02/font00/I<405>"
        funcOneMessage(mswk10695)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        -- Set whenever he reports energy in Dry Land. No script of this stage asks for flag 63.
        be:FLGset(63, 1)
    -- The report is dealt with: he is relieved, Dry Land is quiet.
    elseif be:FLGisOn(368) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10696 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10696)
        mswk10697 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10697)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 46 to 75, before the end of the main story: a second report follows, which flag 369 ends.
elseif be:FLGisOn(97) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(86) == 0 then
    if be:FLGisOn(368) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10698 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10698)
        mswk10699 = "TALKFONT02/font00/I<409>"
        funcOneMessage(mswk10699)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(368) == 1 and be:FLGisOn(369) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10700 = "TALKFONT02/font00/I<410>"
        funcOneMessage(mswk10700)
        mswk10701 = "TALKFONT02/font00/I<411>"
        funcOneMessage(mswk10701)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(368) == 1 and be:FLGisOn(369) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10702 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10702)
        mswk10703 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10703)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 76 and more, before the end of the main story: a third report follows, which flag 370 ends.
elseif be:FLGisOn(97) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(86) == 0 and 1 == 1 then
    if be:FLGisOn(368) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10704 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10704)
        mswk10705 = "TALKFONT02/font00/I<409>"
        funcOneMessage(mswk10705)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(368) == 1 and be:FLGisOn(369) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10706 = "TALKFONT02/font00/I<410>"
        funcOneMessage(mswk10706)
        mswk10707 = "TALKFONT02/font00/I<411>"
        funcOneMessage(mswk10707)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(368) == 1 and be:FLGisOn(369) == 1 and be:FLGisOn(370) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10708 = "TALKFONT02/font00/I<412>"
        funcOneMessage(mswk10708)
        mswk10709 = "TALKFONT02/font00/I<413>"
        funcOneMessage(mswk10709)
        mswk10710 = "TALKFONT02/font00/I<414>"
        funcOneMessage(mswk10710)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(368) == 1 and be:FLGisOn(369) == 1 and be:FLGisOn(370) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10711 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10711)
        mswk10712 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10712)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- From here on the main story is cleared (flag 86). First level 76 and more, again with three reports.
elseif be:FLGisOn(97) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(86) == 1 then
    -- Flag 374: he has already praised the party for destroying Mecha Rogue X. The reports come only after that.
    if be:FLGisOn(374) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10713 = "TALKFONT02/font00/I<415>"
        funcOneMessage(mswk10713)
        mswk10714 = "TALKFONT02/font00/I<416>"
        funcOneMessage(mswk10714)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(374, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10715 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10715)
        mswk10716 = "TALKFONT02/font00/I<409>"
        funcOneMessage(mswk10716)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 1 and be:FLGisOn(369) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10717 = "TALKFONT02/font00/I<410>"
        funcOneMessage(mswk10717)
        mswk10718 = "TALKFONT02/font00/I<411>"
        funcOneMessage(mswk10718)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 1 and be:FLGisOn(369) == 1 and be:FLGisOn(370) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10719 = "TALKFONT02/font00/I<412>"
        funcOneMessage(mswk10719)
        mswk10720 = "TALKFONT02/font00/I<413>"
        funcOneMessage(mswk10720)
        mswk10721 = "TALKFONT02/font00/I<414>"
        funcOneMessage(mswk10721)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 1 and be:FLGisOn(369) == 1 and be:FLGisOn(370) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10722 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10722)
        mswk10723 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10723)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Main story cleared, level 16 to 45: the praise, then one report. Below level 16 no talk is provided after the
-- story.
elseif be:FLGisOn(97) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(86) == 1 then
    if be:FLGisOn(374) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10724 = "TALKFONT02/font00/I<415>"
        funcOneMessage(mswk10724)
        mswk10725 = "TALKFONT02/font00/I<417>"
        funcOneMessage(mswk10725)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(374, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10726 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10726)
        mswk10727 = "TALKFONT02/font00/I<409>"
        funcOneMessage(mswk10727)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10728 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10728)
        mswk10729 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10729)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        -- Only this branch clears flag 0. No script of this stage asks for it.
        be:FLGset(0, 0)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Main story cleared, level 46 to 75: the praise, then two reports.
elseif be:FLGisOn(97) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(86) == 1 then
    if be:FLGisOn(374) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10730 = "TALKFONT02/font00/I<415>"
        funcOneMessage(mswk10730)
        mswk10731 = "TALKFONT02/font00/I<416>"
        funcOneMessage(mswk10731)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(374, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10732 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10732)
        mswk10733 = "TALKFONT02/font00/I<409>"
        funcOneMessage(mswk10733)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 1 and be:FLGisOn(369) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10734 = "TALKFONT02/font00/I<410>"
        funcOneMessage(mswk10734)
        mswk10735 = "TALKFONT02/font00/I<411>"
        funcOneMessage(mswk10735)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(63, 1)
    elseif be:FLGisOn(374) == 1 and be:FLGisOn(368) == 1 and be:FLGisOn(369) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10736 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10736)
        mswk10737 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10737)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
