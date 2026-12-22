-- n_digilff_06.lua
-- Talk of the seventh female Digi-Elf (n_digilff, copy 6) in the lobby: her lines change with the story chapter,
-- flags 1 to 6 and 86, and in the Death Valley chapter also with flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10818 = "TALKFONT02/font00/I<246>"
        funcOneMessage(mswk10818)
        mswk10819 = "TALKFONT02/font00/I<247>"
        funcOneMessage(mswk10819)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10820 = "TALKFONT02/font00/I<248>"
        funcOneMessage(mswk10820)
        mswk10821 = "TALKFONT02/font00/I<249>"
        funcOneMessage(mswk10821)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10822 = "TALKFONT02/font00/I<250>"
        funcOneMessage(mswk10822)
        mswk10823 = "TALKFONT02/font00/I<251>"
        funcOneMessage(mswk10823)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10824 = "TALKFONT02/font00/I<252>"
        funcOneMessage(mswk10824)
        mswk10825 = "TALKFONT02/font00/I<253>"
        funcOneMessage(mswk10825)
        mswk10826 = "TALKFONT02/font00/I<254>"
        funcOneMessage(mswk10826)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10827 = "TALKFONT02/font00/I<255>"
        funcOneMessage(mswk10827)
        mswk10828 = "TALKFONT02/font00/I<256>"
        funcOneMessage(mswk10828)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10829 = "TALKFONT02/font00/I<257>"
        funcOneMessage(mswk10829)
        mswk10830 = "TALKFONT02/font00/I<258>"
        funcOneMessage(mswk10830)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10831 = "TALKFONT02/font00/I<259>"
        funcOneMessage(mswk10831)
        mswk10832 = "TALKFONT02/font00/I<260>"
        funcOneMessage(mswk10832)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10833 = "TALKFONT02/font00/I<261>"
        funcOneMessage(mswk10833)
        mswk10834 = "TALKFONT02/font00/I<262>"
        funcOneMessage(mswk10834)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
