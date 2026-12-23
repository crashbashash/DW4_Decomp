-- n_digilff_01.lua
-- Talk with the Digi-Elf of the armor shop, started when a player hits her. During flag 1 (chapter: the lessons at
-- the beginning) she is still checking the Armor Boards and only talks; later she offers the shop. While flag 574
-- (quest board chain progress 3) is on, the shop is closed for maintenance.
if be:FLGisOn(1) == 1 then
    -- Flag 32: she has already said during the lessons that she is busy. Only this talk asks for it.
    if be:FLGisOn(32) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11140 = "TALKFONT02/font00/I<103>"
        funcOneMessage(mswk11140)
        mswk11141 = "TALKFONT02/font00/I<104>"
        funcOneMessage(mswk11141)
        mswk11142 = "TALKFONT02/font00/I<105>"
        funcOneMessage(mswk11142)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(32, 1)
    -- Each further talk during the lessons: one page, she is almost done.
    elseif be:FLGisOn(32) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11143 = "TALKFONT02/font00/I<106>"
        funcOneMessage(mswk11143)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        -- The developers' warning that a case of the talk is missing; it shows nothing and is never reached.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    -- g_lFLG07 is 1 once she has offered the shop during this visit to the stage; it is lost when the stage is left.
    if be:FLGisOn(574) == 0 and g_lFLG07 ~= 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11144 = "TALKFONT02/font00/I<107>"
        funcOneMessage(mswk11144)
        mswk11145 = "TALKFONT02/font00/I<104>"
        funcOneMessage(mswk11145)
        mswk11146 = "TALKFONT02/font00/I<108>"
        funcOneMessage(mswk11146)
        -- The choice whether to enter the armor shop: the first answer opens it, the second ends the talk.
        be:DMsetLua("bML01010.lua")
        be:DMrun()
        g_lFLG07 = 1
    -- Further talks in the same visit: a short welcome, then the same choice.
    elseif be:FLGisOn(574) == 0 and g_lFLG07 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11147 = "TALKFONT02/font00/I<109>"
        funcOneMessage(mswk11147)
        be:DMsetLua("bML01010.lua")
        be:DMrun()
    -- No choice here: she apologises that the system is under maintenance again. No script of this stage sets flag
    -- 574.
    elseif be:FLGisOn(574) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk11148 = "TALKFONT02/font00/I<110>"
        funcOneMessage(mswk11148)
        mswk11149 = "TALKFONT02/font00/I<111>"
        funcOneMessage(mswk11149)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
