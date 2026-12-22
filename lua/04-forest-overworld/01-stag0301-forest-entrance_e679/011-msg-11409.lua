-- n_recorder_01.lua
-- Talk of the second recorder (recorder 1): opens the message window, shows three pages one after another and closes
-- it. It is the same every time and sets no flag.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11409 = "TALKFONT01/font00/I<22>"
        funcOneMessage(mswk11409)
        mswk11410 = "TALKFONT01/font00/I<23>"
        funcOneMessage(mswk11410)
        mswk11411 = "TALKFONT01/font00/I<24>"
        funcOneMessage(mswk11411)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
