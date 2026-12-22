-- n_digilff_00.lua
-- Talk with the female Digi-Elf number 0. During flag 1 (chapter: the lessons at the beginning) she only talks, and
-- flag 31 (shop NPC dialogue) remembers the first time; after the lessons she goes on to the script bML01008.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(31) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11135 = "TALKFONT02/font00/I<98>"
        funcOneMessage(mswk11135)
        mswk11136 = "TALKFONT02/font00/I<99>"
        funcOneMessage(mswk11136)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(31, 1)
    elseif be:FLGisOn(31) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11137 = "TALKFONT02/font00/I<100>"
        funcOneMessage(mswk11137)
        mswk11138 = "TALKFONT02/font00/I<101>"
        funcOneMessage(mswk11138)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11139 = "TALKFONT02/font00/I<102>"
        funcOneMessage(mswk11139)
        be:DMsetLua("bML01008.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
