-- n_recorder_00.lua
-- Shows the three-page message of a recorder, one of the three that stand in this stage, and closes the window again.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11361 = "TALKFONT01/font00/I<35>"
        funcOneMessage(mswk11361)
        mswk11362 = "TALKFONT01/font00/I<36>"
        funcOneMessage(mswk11362)
        mswk11363 = "TALKFONT01/font00/I<37>"
        funcOneMessage(mswk11363)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
