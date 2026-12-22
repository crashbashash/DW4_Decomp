-- n_recorder_01.lua
-- Shows the four-page message of a recorder, one of the three that stand in this stage, and closes the window again.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11364 = "TALKFONT01/font00/I<38>"
        funcOneMessage(mswk11364)
        mswk11365 = "TALKFONT01/font00/I<39>"
        funcOneMessage(mswk11365)
        mswk11366 = "TALKFONT01/font00/I<40>"
        funcOneMessage(mswk11366)
        mswk11367 = "TALKFONT01/font00/I<41>"
        funcOneMessage(mswk11367)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
