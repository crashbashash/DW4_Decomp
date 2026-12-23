-- n_digilff_00.lua
-- Talk of the first Digi-Elf (copy 0), the Call Keeper, who can call friends over to this server to play together. It
-- leads on to the choice in bML01007.lua, whose first answer runs callshop.lua. While flag 571 (a quest is in
-- progress) is on she only says that her system has an error and closes the talk.

-- Flag 1: the chapter of the lessons at the beginning.
if be:FLGisOn(1) == 1 then
    -- Flag 571: set by the scripts that start a quest. Flag 33: she has already introduced herself during the
    -- lessons.
    if be:FLGisOn(571) == 0 and be:FLGisOn(33) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10347 = "TALKFONT02/font00/I<110>"
        funcOneMessage(mswk10347)
        mswk10348 = "TALKFONT02/font00/I<111>"
        funcOneMessage(mswk10348)
        -- Asks the player to choose: go on to callshop.lua, or hear one more line and end the talk.
        be:DMsetLua("bML01007.lua")
        be:DMrun()
        be:FLGset(33, 1)
    -- Later talks during the lessons: she gives her title, then asks the same question.
    elseif be:FLGisOn(571) == 0 and be:FLGisOn(33) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10349 = "TALKFONT02/font00/I<112>"
        funcOneMessage(mswk10349)
        mswk10350 = "TALKFONT02/font00/I<111>"
        funcOneMessage(mswk10350)
        be:DMsetLua("bML01007.lua")
        be:DMrun()
    -- A quest is in progress: no friends can be called, she puts it down to a system error.
    elseif be:FLGisOn(571) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10351 = "TALKFONT02/font00/I<113>"
        funcOneMessage(mswk10351)
        mswk10352 = "TALKFONT02/font00/I<114>"
        funcOneMessage(mswk10352)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        -- Developers' warning that the talk has a gap in its conditions; shows nothing in the finished game.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 1 off: she opens with the same page as in the first talk, then asks with another text. While flag 571 is on,
-- she gives the same refusal. Flag 33 plays no part here.
elseif be:FLGisOn(1) == 0 then
    if be:FLGisOn(571) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10353 = "TALKFONT02/font00/I<110>"
        funcOneMessage(mswk10353)
        mswk10354 = "TALKFONT02/font00/I<115>"
        funcOneMessage(mswk10354)
        be:DMsetLua("bML01007.lua")
        be:DMrun()
    elseif be:FLGisOn(571) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10355 = "TALKFONT02/font00/I<113>"
        funcOneMessage(mswk10355)
        mswk10356 = "TALKFONT02/font00/I<114>"
        funcOneMessage(mswk10356)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
