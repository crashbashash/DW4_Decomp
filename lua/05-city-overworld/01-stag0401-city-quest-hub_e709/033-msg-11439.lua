-- n_recorder_02.lua
-- Talk of the third recorder (n_recorder, copy 2): two pages that differ by quest, one pair for flag 376 (quest under
-- way: Barbarian Cave), another for flag 379 (quest under way: Captive Dungeon). With neither flag on, nothing is
-- shown.
if be:FLGisOn(376) == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11439 = "TALKFONT01/font00/I<38>"
        funcOneMessage(mswk11439)
        mswk11440 = "TALKFONT01/font00/I<39>"
        funcOneMessage(mswk11440)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(379) == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11441 = "TALKFONT01/font00/I<40>"
        funcOneMessage(mswk11441)
        mswk11442 = "TALKFONT01/font00/I<41>"
        funcOneMessage(mswk11442)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
