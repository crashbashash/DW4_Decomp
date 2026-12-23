-- n_digilfm_02.lua
-- Talk with the male Digi-Elf number 2, who stands here once flag 98 (valley river story event done) is on. He
-- reports up to three energy build-ups in the Venom Jungle, one more at each of player 1's levels 16, 46 and 76, and
-- gives thanks when they are dealt with (flags 371 to 373). Reporting one sets flag 64; no script of this stage asks
-- for it.

-- Flags 908, 909 and 910: player 1 has reached level 16, 46, 76. Worked out anew at each talk, as start.lua does too.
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
-- Below level 16: only thanks for the help so far, and no new trouble is reported.
if be:FLGisOn(98) == 1 and be:FLGisOn(908) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11091 = "TALKFONT02/font00/I<165>"
        funcOneMessage(mswk11091)
        mswk11092 = "TALKFONT02/font00/I<166>"
        funcOneMessage(mswk11092)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 16 to 45, main story not cleared (flag 86 off): only the first incident can come up.
elseif be:FLGisOn(98) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(86) == 0 then
    -- Flag 371: the first Venom Jungle incident is settled. No script of this stage sets it.
    if be:FLGisOn(371) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11093 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk11093)
        mswk11094 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk11094)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        -- Flag 64: he has reported an incident. It is set the same way for all three; what it starts is not shown in
        -- this stage.
        be:FLGset(64, 1)
    elseif be:FLGisOn(371) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11095 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk11095)
        mswk11096 = "TALKFONT02/font00/I<170>"
        funcOneMessage(mswk11096)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 46 to 75, main story not cleared: a second incident can follow the first.
elseif be:FLGisOn(98) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(86) == 0 then
    if be:FLGisOn(371) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11097 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk11097)
        mswk11098 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk11098)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    -- Flag 372: the second incident is settled. While it is off he reports the energy again. No script of this stage
    -- sets it.
    elseif be:FLGisOn(371) == 1 and be:FLGisOn(372) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11099 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk11099)
        mswk11100 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk11100)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(371) == 1 and be:FLGisOn(372) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11101 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk11101)
        mswk11102 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk11102)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 76 and more, main story not cleared: a third incident can follow.
elseif be:FLGisOn(98) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(86) == 0 then
    if be:FLGisOn(371) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11103 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk11103)
        mswk11104 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk11104)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(371) == 1 and be:FLGisOn(372) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11105 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk11105)
        mswk11106 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk11106)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    -- Flag 373: the third incident is settled. While it is off he reports the third one. No script of this stage sets
    -- it.
    elseif be:FLGisOn(371) == 1 and be:FLGisOn(372) == 1 and be:FLGisOn(373) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11107 = "TALKFONT02/font00/I<174>"
        funcOneMessage(mswk11107)
        mswk11108 = "TALKFONT02/font00/I<175>"
        funcOneMessage(mswk11108)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(371) == 1 and be:FLGisOn(372) == 1 and be:FLGisOn(373) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11109 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk11109)
        mswk11110 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk11110)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 76 and more, main story cleared (flag 86): the same three incidents, after one talk about the victory.
elseif be:FLGisOn(98) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(86) == 1 then
    -- Flag 375: he has spoken about the party's victory over the final boss. That talk comes only once.
    if be:FLGisOn(375) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11111 = "TALKFONT02/font00/I<176>"
        funcOneMessage(mswk11111)
        mswk11112 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk11112)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(375, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11113 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk11113)
        mswk11114 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk11114)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 1 and be:FLGisOn(372) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11115 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk11115)
        mswk11116 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk11116)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 1 and be:FLGisOn(372) == 1 and be:FLGisOn(373) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11117 = "TALKFONT02/font00/I<174>"
        funcOneMessage(mswk11117)
        mswk11118 = "TALKFONT02/font00/I<175>"
        funcOneMessage(mswk11118)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    -- All three incidents are settled: thanks, with a last page of its own.
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 1 and be:FLGisOn(372) == 1 and be:FLGisOn(373) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11119 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk11119)
        mswk11120 = "TALKFONT02/font00/I<178>"
        funcOneMessage(mswk11120)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 16 to 45, main story cleared: the talk about the victory, then the first incident only.
elseif be:FLGisOn(98) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(86) == 1 then
    if be:FLGisOn(375) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11121 = "TALKFONT02/font00/I<176>"
        funcOneMessage(mswk11121)
        mswk11122 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk11122)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(375, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11123 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk11123)
        mswk11124 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk11124)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11125 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk11125)
        mswk11126 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk11126)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level 46 to 75, main story cleared: the talk about the victory, then the first and second incident.
elseif be:FLGisOn(98) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(86) == 1 then
    if be:FLGisOn(375) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11127 = "TALKFONT02/font00/I<176>"
        funcOneMessage(mswk11127)
        mswk11128 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk11128)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(375, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11129 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk11129)
        mswk11130 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk11130)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 1 and be:FLGisOn(372) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11131 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk11131)
        mswk11132 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk11132)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(64, 1)
    elseif be:FLGisOn(375) == 1 and be:FLGisOn(371) == 1 and be:FLGisOn(372) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11133 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk11133)
        mswk11134 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk11134)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
