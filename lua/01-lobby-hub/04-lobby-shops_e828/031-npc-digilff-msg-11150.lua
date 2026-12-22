-- n_digilff_02.lua
-- Talk with the female Digi-Elf number 2, who only chats. Her lines follow the story chapter (flags 1 to 6), change
-- within chapter 2 once flag 20 (Leomon is free, Goblin Fortress is done) is on, and end with flag 86 (final boss
-- beaten).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11150 = "TALKFONT02/font00/I<112>"
        funcOneMessage(mswk11150)
        mswk11151 = "TALKFONT02/font00/I<113>"
        funcOneMessage(mswk11151)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11152 = "TALKFONT02/font00/I<114>"
        funcOneMessage(mswk11152)
        mswk11153 = "TALKFONT02/font00/I<115>"
        funcOneMessage(mswk11153)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11154 = "TALKFONT02/font00/I<116>"
        funcOneMessage(mswk11154)
        mswk11155 = "TALKFONT02/font00/I<117>"
        funcOneMessage(mswk11155)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11156 = "TALKFONT02/font00/I<118>"
        funcOneMessage(mswk11156)
        mswk11157 = "TALKFONT02/font00/I<119>"
        funcOneMessage(mswk11157)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11158 = "TALKFONT02/font00/I<120>"
        funcOneMessage(mswk11158)
        mswk11159 = "TALKFONT02/font00/I<121>"
        funcOneMessage(mswk11159)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11160 = "TALKFONT02/font00/I<122>"
        funcOneMessage(mswk11160)
        mswk11161 = "TALKFONT02/font00/I<123>"
        funcOneMessage(mswk11161)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11162 = "TALKFONT02/font00/I<124>"
        funcOneMessage(mswk11162)
        mswk11163 = "TALKFONT02/font00/I<125>"
        funcOneMessage(mswk11163)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11164 = "TALKFONT02/font00/I<126>"
        funcOneMessage(mswk11164)
        mswk11165 = "TALKFONT02/font00/I<127>"
        funcOneMessage(mswk11165)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
