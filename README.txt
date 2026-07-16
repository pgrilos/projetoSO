hOSpital

hOSpital is a small C project that simulates a simple hospital workflow.
It uses multiple processes to represent patients, receptionists, and doctors.
The system manages admissions through shared memory and semaphores, so the different parts of the program can work together safely.

How it works
- The main process reads configuration data from a file.
- It creates several patient, receptionist, and doctor processes.
- Admissions are passed between these processes step by step.
- The user can create new admissions, check their status, view system information, or stop the program.

Main commands
- ad patient doctor: create a new admission
- info id: show the status of an admission
- help: show available commands
- status: show current program state
- end: stop the program

Build
Run the following command:
make

Run
Run the program with a configuration file:
./bin/hOSpital config.txt

Created by
- Pedro Silva
- Eduardo Marques
- Ravi Abreu
