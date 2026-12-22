-- n_recorder_02.lua
-- Plays the message of the third recorder (n_recorder) in the desert canyon: two pages in a message window, one after
-- the other.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11401 = "TALKFONT01/font00/I<17>"
        funcOneMessage(mswk11401)
        mswk11402 = "TALKFONT01/font00/I<18>"
        funcOneMessage(mswk11402)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
