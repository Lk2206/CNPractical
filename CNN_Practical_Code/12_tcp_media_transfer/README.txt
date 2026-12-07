TCP AUDIO / VIDEO FILE TRANSFER

Use the TCP file transfer pair from Practical 10:
- Server: compile/run tcp_file_server.cpp on receiver (default port 5001).
- Client: compile/run tcp_file_client.cpp on sender.
- Pass an audio file (.mp3/.wav) or video file (.mp4/.avi) as the file-path argument.
Example:
  tcp_file_server.exe 5001
  tcp_file_client.exe 192.168.1.20 song.mp3 5001
  tcp_file_client.exe 192.168.1.20 clip.mp4 5001

TCP sends raw bytes; it does not need separate audio/video encoding logic.
