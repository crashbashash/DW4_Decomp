-- n_recorder_01.lua
-- Talk with recorder 1, run by the scene that starts when a player hits it: opens the message window, shows three
-- pages one after the other and closes it.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11374 = "TALKFONT01/font00/I<21>"
        funcOneMessage(mswk11374)
        mswk11375 = "TALKFONT01/font00/I<22>"
        funcOneMessage(mswk11375)
        mswk11376 = "TALKFONT01/font00/I<23>"
        funcOneMessage(mswk11376)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
