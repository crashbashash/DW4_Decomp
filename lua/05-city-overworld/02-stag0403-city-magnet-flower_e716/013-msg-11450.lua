-- n_recorder_01.lua
-- Shows the four pages of message of recorder 1, started when a player hits (talks to) that recorder.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11450 = "TALKFONT01/font00/I<17>"
        funcOneMessage(mswk11450)
        mswk11451 = "TALKFONT01/font00/I<18>"
        funcOneMessage(mswk11451)
        mswk11452 = "TALKFONT01/font00/I<19>"
        funcOneMessage(mswk11452)
        mswk11453 = "TALKFONT01/font00/I<20>"
        funcOneMessage(mswk11453)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
