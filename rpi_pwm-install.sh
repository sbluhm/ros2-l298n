cd /usr/local/src
git clone https://github.com/berndporr/rpi_pwm.git ||:
cd rpi_pwm
git branch example dc0d53899cfdfaee84cb2a789d584e985078e4a5
git switch example
cmake .
make

