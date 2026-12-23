-- n_digilff_02.lua
-- Talk of the third Digi-Elf (copy 2) in the lobby, with lines chosen by story chapter: weapon slots, the way to the
-- commander, hints about the open region, thanks at the end. She has no lines after Death Valley's boss (flag 3), nor
-- in the Death Valley chapter once Leomon is free (flag 20).

-- Flag 1: the lessons at the beginning.
if be:FLGisOn(1) == 1 then
    -- Flag 406 is not set in this stage and its meaning is not known. While it is off she explains the weapon slots.
    if be:FLGisOn(406) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10374 = "TALKFONT02/font00/I<133>"
        funcOneMessage(mswk10374)
        mswk10375 = "TALKFONT02/font00/I<134>"
        funcOneMessage(mswk10375)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        -- What flag 0 stands for is not known; no script of this stage asks for it.
        be:FLGset(0, 1)
    -- With flag 406 on she greets the new member and sends the party to the commander.
    elseif be:FLGisOn(406) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10376 = "TALKFONT02/font00/I<135>"
        funcOneMessage(mswk10376)
        mswk10377 = "TALKFONT02/font00/I<136>"
        funcOneMessage(mswk10377)
        mswk10378 = "TALKFONT02/font00/I<137>"
        funcOneMessage(mswk10378)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 2: Death Valley is open. Flag 20 off: Leomon is not yet free.
elseif be:FLGisOn(2) == 1 and be:FLGisOn(20) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10379 = "TALKFONT02/font00/I<138>"
        funcOneMessage(mswk10379)
        mswk10380 = "TALKFONT02/font00/I<139>"
        funcOneMessage(mswk10380)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 4: Dry Land is open. With flag 82 on she says that Leomon is back at his booth; it is not set in this stage.
elseif be:FLGisOn(4) == 1 and be:FLGisOn(82) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10381 = "TALKFONT02/font00/I<140>"
        funcOneMessage(mswk10381)
        mswk10382 = "TALKFONT02/font00/I<141>"
        funcOneMessage(mswk10382)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 5: Venom Jungle is open.
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10383 = "TALKFONT02/font00/I<142>"
        funcOneMessage(mswk10383)
        mswk10384 = "TALKFONT02/font00/I<143>"
        funcOneMessage(mswk10384)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 6: Machine Pit is open.
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10385 = "TALKFONT02/font00/I<144>"
        funcOneMessage(mswk10385)
        mswk10386 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk10386)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 86: the final boss is beaten. Flag 352: she has already welcomed the party back.
elseif be:FLGisOn(86) == 1 then
    if be:FLGisOn(352) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10387 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk10387)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(352, 1)
    -- From the second talk on she only reminds the players to save.
    elseif be:FLGisOn(352) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10388 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk10388)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
