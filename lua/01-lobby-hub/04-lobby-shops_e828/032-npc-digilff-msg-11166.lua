-- n_digilff_03.lua
-- Talk with the female Digi-Elf number 3, who only chats, started when a player hits her. Her lines follow the story
-- chapter (flags 1 to 6), flag 20 (Leomon is free, Goblin Fortress is done) and flag 86 (final boss beaten). In
-- chapter 2, while flag 20 is off, the talk also sets flag 0, which no script of this stage asks for.

-- Chapter of the lessons at the beginning: she asks for patience with the system maintenance.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11166 = "TALKFONT02/font00/I<128>"
        funcOneMessage(mswk11166)
        mswk11167 = "TALKFONT02/font00/I<129>"
        funcOneMessage(mswk11167)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        -- The developers' warning that a case of the talk is missing; it shows nothing and is never reached.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Chapter 2, Death Valley is open. Before Leomon is free she warns that the valley cannot be scanned.
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11168 = "TALKFONT02/font00/I<130>"
        funcOneMessage(mswk11168)
        mswk11169 = "TALKFONT02/font00/I<131>"
        funcOneMessage(mswk11169)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        -- What flag 0 stands for is not known; Prince Mamemon's talk (n_prmame_00.lua) clears it again.
        be:FLGset(0, 1)
    -- Leomon is free: she tells where the captured Digi-Elves are, in the Numenume River beyond Death Valley.
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11170 = "TALKFONT02/font00/I<132>"
        funcOneMessage(mswk11170)
        mswk11171 = "TALKFONT02/font00/I<133>"
        funcOneMessage(mswk11171)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Death Valley's boss is beaten: she tells where the console of the Protection System is, and urges haste.
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11172 = "TALKFONT02/font00/I<134>"
        funcOneMessage(mswk11172)
        mswk11173 = "TALKFONT02/font00/I<135>"
        funcOneMessage(mswk11173)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Dry Land is open: she warns that the X Virus keeps it from being scanned.
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11174 = "TALKFONT02/font00/I<136>"
        funcOneMessage(mswk11174)
        mswk11175 = "TALKFONT02/font00/I<137>"
        funcOneMessage(mswk11175)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Venom Jungle is open: she talks about the Mecha Rogues, who used to be Digimon.
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11176 = "TALKFONT02/font00/I<138>"
        funcOneMessage(mswk11176)
        mswk11177 = "TALKFONT02/font00/I<139>"
        funcOneMessage(mswk11177)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Machine Pit is open: she calls Mecha Rogue X a coward and asks the players not to lose.
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11178 = "TALKFONT02/font00/I<140>"
        funcOneMessage(mswk11178)
        mswk11179 = "TALKFONT02/font00/I<141>"
        funcOneMessage(mswk11179)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The main story is over: she wonders who Mecha Rogue X was.
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11180 = "TALKFONT02/font00/I<142>"
        funcOneMessage(mswk11180)
        mswk11181 = "TALKFONT02/font00/I<143>"
        funcOneMessage(mswk11181)
        mswk11182 = "TALKFONT02/font00/I<144>"
        funcOneMessage(mswk11182)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
