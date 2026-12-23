-- n_digilff_04.lua
-- Talk with the female Digi-Elf number 4, the bank keeper, started when a player hits her. She greets him and goes on
-- to bML01005.lua, the choice whether to open the bank, during the lessons and after them. Once flag 572 (quest board
-- chain progress 1) is on, she only says that the bank is out of order.

-- Flag 1: chapter of the lessons at the beginning. The bank can be used even then.
if be:FLGisOn(1) == 1 then
    -- Flag 30: she has introduced herself during the lessons. From the second talk on the greeting is one short page.
    if be:FLGisOn(30) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11183 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk11183)
        mswk11184 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk11184)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        be:FLGset(30, 1)
    elseif be:FLGisOn(30) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11185 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk11185)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    else
        -- Developers' warning that a case of the talk is missing; it cannot be reached.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    -- After the lessons g_lFLG06 remembers the long greeting, but only until the stage is left; flag 30 is not asked
    -- here.
    if be:FLGisOn(572) == 0 and g_lFLG06 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11186 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk11186)
        mswk11187 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk11187)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
        g_lFLG06 = 1
    elseif be:FLGisOn(572) == 0 and g_lFLG06 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11188 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk11188)
        be:DMsetLua("bML01005.lua")
        be:DMrun()
    -- Flag 572 on: the bank is closed for repairs, so no choice follows and the talk ends. No script of this stage
    -- sets or clears the flag.
    elseif be:FLGisOn(572) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11189 = "TALKFONT02/font00/I<148>"
        funcOneMessage(mswk11189)
        mswk11190 = "TALKFONT02/font00/I<149>"
        funcOneMessage(mswk11190)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
