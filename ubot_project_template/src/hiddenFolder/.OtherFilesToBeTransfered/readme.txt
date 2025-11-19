For digitalIO


Copy directory ".digitalIO" into "home/ubilinux/" Then
1. digitalIOShutdown.service
2. digitalIOStart.service 
Both These Files are to be copied into "/etc/systemd/system/" directory
Then both these commands are supposed to be run 
$ sudo systemctl enable <serviceName>
$ sudo systemctl start <serviceName>

Tip: <serviceName>.service

For Sending Email

1. Do "sudo apt install mutt"
2. Copy '.mutt' to home folder.
3. Go to the directory "/home/ubilinux/config_files/"
4. Copy "emailBody.txt" to config_files directory
3. Create reportEmailID.txt and machineName.txt with the email ID and the machine name respectively.
