-- n_recorder_00.lua
-- Plays the recorder's message: opens the message window, shows four pages one after another, each waiting for a
-- button, and closes it. Runs when a player hits recorder 0.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11428 = "TALKFONT01/font00/I<11>"
        funcOneMessage(mswk11428)
        mswk11429 = "TALKFONT01/font00/I<12>"
        funcOneMessage(mswk11429)
        mswk11430 = "TALKFONT01/font00/I<13>"
        funcOneMessage(mswk11430)
        mswk11431 = "TALKFONT01/font00/I<14>"
        funcOneMessage(mswk11431)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
