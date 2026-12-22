-- n_recorder_00.lua
-- Plays the message of recorder 0 when a player has hit it: opens the window, shows three pages one after another and
-- closes it.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11390 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk11390)
        mswk11391 = "TALKFONT01/font00/I<17>"
        funcOneMessage(mswk11391)
        mswk11392 = "TALKFONT01/font00/I<18>"
        funcOneMessage(mswk11392)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
