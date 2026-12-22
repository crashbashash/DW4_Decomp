-- n_recorder_00.lua
-- Talk of recorder 0, run when a player hits it: opens the message window, shows four pages one after the other and
-- closes it again.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11377 = "TALKFONT01/font00/I<15>"
        funcOneMessage(mswk11377)
        mswk11378 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk11378)
        mswk11379 = "TALKFONT01/font00/I<17>"
        funcOneMessage(mswk11379)
        mswk11380 = "TALKFONT01/font00/I<18>"
        funcOneMessage(mswk11380)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
