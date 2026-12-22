-- n_recorder_00.lua
-- Talk with recorder 0, run by the scene that starts when a player hits it: opens the message window, shows three
-- pages one after the other and closes it.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11371 = "TALKFONT01/font00/I<18>"
        funcOneMessage(mswk11371)
        mswk11372 = "TALKFONT01/font00/I<19>"
        funcOneMessage(mswk11372)
        mswk11373 = "TALKFONT01/font00/I<20>"
        funcOneMessage(mswk11373)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
