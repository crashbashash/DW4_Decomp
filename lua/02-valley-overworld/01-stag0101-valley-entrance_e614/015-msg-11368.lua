-- n_recorder_02.lua
-- Shows the three-page message of a recorder, one of the three that stand in this stage, and closes the window again.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11368 = "TALKFONT01/font00/I<42>"
        funcOneMessage(mswk11368)
        mswk11369 = "TALKFONT01/font00/I<43>"
        funcOneMessage(mswk11369)
        mswk11370 = "TALKFONT01/font00/I<44>"
        funcOneMessage(mswk11370)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
