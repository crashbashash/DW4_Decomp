-- n_recorder_00.lua
-- Talk of the first recorder (recorder 0): opens the message window, shows three pages one after another and closes
-- it. It is the same every time and sets no flag.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11406 = "TALKFONT01/font00/I<19>"
        funcOneMessage(mswk11406)
        mswk11407 = "TALKFONT01/font00/I<20>"
        funcOneMessage(mswk11407)
        mswk11408 = "TALKFONT01/font00/I<21>"
        funcOneMessage(mswk11408)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
