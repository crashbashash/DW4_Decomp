-- n_recorder_01.lua
-- Talk of recorder 1, run when a player hits it: opens the message window, shows three pages one after the other and
-- closes it again.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11381 = "TALKFONT01/font00/I<19>"
        funcOneMessage(mswk11381)
        mswk11382 = "TALKFONT01/font00/I<20>"
        funcOneMessage(mswk11382)
        mswk11383 = "TALKFONT01/font00/I<21>"
        funcOneMessage(mswk11383)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
