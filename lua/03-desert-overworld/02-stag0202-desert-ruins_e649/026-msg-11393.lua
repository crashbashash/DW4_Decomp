-- n_recorder_01.lua
-- Plays the message of recorder 1 when a player has hit it: opens the window, shows two pages one after another and
-- closes it.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11393 = "TALKFONT01/font00/I<19>"
        funcOneMessage(mswk11393)
        mswk11394 = "TALKFONT01/font00/I<20>"
        funcOneMessage(mswk11394)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
