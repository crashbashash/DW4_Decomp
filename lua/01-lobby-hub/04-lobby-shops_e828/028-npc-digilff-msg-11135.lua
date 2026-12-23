-- n_digilff_00.lua
-- Talk with the female Digi-Elf number 0, who keeps the disk shop. During the lessons at the beginning (flag 1) the
-- shop is closed for maintenance and she only says so; after them she greets the player, and bML01008.lua lets him
-- choose whether to open the disk shop.
if be:FLGisOn(1) == 1 then
    -- Flag 31: she has already said that the shop is closed. From the second talk on she says that it is not ready
    -- yet.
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
-- After the lessons the shop is open: a greeting, then the choice whether to enter it.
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
