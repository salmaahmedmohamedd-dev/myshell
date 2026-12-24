#include <stdio.h>
#include <string.h> 
#include <unistd.h> //fork execvp
#include <sys/wait.h>//waitpid
#include <stdlib.h>//exit()
#include <fcntl.h>// for open()
#include <signal.h> //step en ctrl c shouldnt kill the shell
#include <limits.h>

// ANSI color codes for prompt (green = last command succeeded, red = failed)
#define COLOR_GREEN "\033[1;32m"
#define COLOR_RED   "\033[1;31m"
#define COLOR_RESET "\033[0m"

#define MAX_ARGS 64 // size of args[], including the final NULL that execvp needs


//line user typing and args is where we will store each token
static char prev_dir[PATH_MAX] = ""; //keeping track of prev directory
static int last_status = 0; // exit status of the last foreground command (0 = success)


//returns 0 on success, -1 if the line has more words than args[] can hold
int tokensize(char line[],char *args[]){
char *token=strtok(line," ");
int i=0;
while(token!=NULL){
  if (i>=MAX_ARGS-1){//keep the last slot for NULL
    args[0]=NULL;
    return -1;
  }
  args[i]=token;//store pointer to the token as each element is pointer to a string
  i++;
token=strtok(NULL," ");//get next token from where last place was.strtok btfhm el 7ga 7ta law fe spaces
}
args[i]=NULL;//execvp expects array to end with null
return 0;
}

int main() {
  char line[1024];
  char *args[MAX_ARGS];//to point to each token
  signal(SIGINT,SIG_IGN);//shell ignores ctrl c.signal interrupt deh el bt7sal lma ctrl c,wl action ignore.abl el while bcz we want to ignore during its lifetime
while(1){
  int status;
pid_t finished;//create another process
while ((finished = waitpid(-1, &status, WNOHANG)) > 0)//no zombie.-1 means wait for any child.whohang means if nobody finished return immediately.
{
    printf("[process %d finished]\n", finished);
}
// Color the prompt based on the exit status of the last foreground command.
// last_status is 0 on success (or first run), non-zero on failure.
if (last_status == 0) {
    printf(COLOR_GREEN "mybash" COLOR_RESET " ");
} else {
    printf(COLOR_RED "mybash" COLOR_RESET " ");
}
fflush(stdout);//print each token to verify parsing workstdout//forces prompt to appear immediately.shows its waiting
if (fgets(line,sizeof(line),stdin)==NULL){
break;//
}
line[strcspn(line,"\n")] ='\0';//string complement span.replace line with \n
if (tokensize(line,args)==-1){//to split cmd to individ words
  fprintf(stderr,"mybash: too many arguments (max %d words)\n",MAX_ARGS-1);
  last_status=1;
  continue;
}
        if (args[0]==NULL){
          continue;}
if (strcmp(args[0],"exit")==0){
break;
}

if (strcmp(args[0],"cd")==0){
  char cwd_before[PATH_MAX];   // save current dir BEFORE moving, so we can remember it as "previous"
  char target[PATH_MAX];       // the actual path we will chdir() into
  char *home = getenv("HOME"); // needed for ~ and no-arg case

  // grab current dir first, so "cd -" works next time
  if (getcwd(cwd_before, sizeof(cwd_before)) == NULL) {
    perror("cd: getcwd failed");
    continue;
  }

  if (args[1]==NULL){
    // "cd" with no args -> go home
    if (home == NULL) {
      fprintf(stderr, "cd: HOME not set\n");
      continue;
    }
    strncpy(target, home, sizeof(target)-1);
    target[sizeof(target)-1] = '\0';
  }
  else if (strcmp(args[1],"-")==0){
    // "cd -" -> go to previous directory
    if (strlen(prev_dir) == 0) {
      fprintf(stderr, "cd: OLDPWD not set\n");
      continue;
    }
    strncpy(target, prev_dir, sizeof(target)-1);
    target[sizeof(target)-1] = '\0';
    printf("%s\n", target); // real shells echo the dir when using cd -
  }
  else if (strcmp(args[1],"~")==0){
    // "cd ~" -> go home (explicit tilde)
    if (home == NULL) {
      fprintf(stderr, "cd: HOME not set\n");
      continue;
    }
    strncpy(target, home, sizeof(target)-1);
    target[sizeof(target)-1] = '\0';
  }
  else if (args[1][0]=='~'){
    // "cd ~/something" -> expand leading tilde
    if (home == NULL) {
      fprintf(stderr, "cd: HOME not set\n");
      continue;
    }
    snprintf(target, sizeof(target), "%s%s", home, args[1]+1);
  }
  else {
    // normal path, also handles ".." and "." since chdir() understands those natively
    strncpy(target, args[1], sizeof(target)-1);
    target[sizeof(target)-1] = '\0';
  }

  if (chdir(target)!=0){
    perror("cd");
    continue;
  }

  // success: remember where we WERE, so next "cd -" can jump back
  strncpy(prev_dir, cwd_before, sizeof(prev_dir)-1);
  prev_dir[sizeof(prev_dir)-1] = '\0';

  continue;
}

if (strcmp(args[0],"pwd")==0){
  char cwd[1024];
  if (getcwd(cwd,sizeof(cwd))!=NULL)
    printf("%s\n",cwd);
  else
    perror("pwd");
  continue;
}
if (strcmp(args[0], "help") == 0) {
    printf("Built-in commands:\n");
    printf("cd\n");
    printf("pwd\n");
    printf("help\n");
    printf("exit\n");
    continue;
}
//sleep step
int background=0;
int i=0;
while (args[i] != NULL)
{
    i++;
}
if (i > 0 && strcmp(args[i-1], "&")==0){//[i-1] to get the & sleep 5 &.i>0 make sure there is an arg
  background=1;//flag
  args[i-1]=NULL;//removes & from list

}


//for i/o redirection
char *append_file = NULL;
char *output_file = NULL;//points to nothing so when user types we change it
char *input_file = NULL;
for (int i = 0; args[i] != NULL; i++) {
    if (strcmp(args[i], ">>") == 0) {//append redirection
        if (args[i + 1] == NULL) {
            printf("Syntax error: expected filename after >>\n");
            args[i] = NULL;
            break;
        }
        append_file = args[i + 1];//makes append_file point to same string already stored in args
        args[i] = NULL;//execvp never reaches the arg as it stops at the first null

    } else if (strcmp(args[i], ">") == 0) {//if arg = ">"
        if (args[i + 1] == NULL) {//checks if there is file after null
            printf("Syntax error: expected filename after >\n");
            args[i] = NULL;
            break;
        }
        output_file = args[i + 1];//makes output point to same string already stores in args

        args[i] = NULL;//execvp never reaches the arg as it stops at the first null so it will see ls -l null exactly like we want

    } else if (strcmp(args[i], "<") == 0) {//input redirection

        if (args[i + 1] == NULL) {
            printf("Syntax error: expected filename after <\n");
            args[i] = NULL;
            break;
        }
        input_file = args[i + 1];
        args[i] = NULL;
    }
}
//pipe detection
char **cmd2=NULL;//ptr to ptr to char like ["ls","-l",Null]null to know when to end
int available=0;//flag is to assume no pipe 
int fd[2];//pipe file descriptors,fd[0]=read end,fd[1]=write end.moved outside the loop so it's visible below (was declared inside an else-if before which never actually ran)
for (int i=0;args[i]!=NULL;i++){
  if(strcmp(args[i],"|")==0){
    available=1;//contains pipe
      args[i]=NULL;//same idea that execvp sees ls -l NULL
    cmd2=&args[i+1];//points to start of second cmd
    break;
  }
}

if (available){
  if (cmd2==NULL || cmd2[0]==NULL){//lw l "|" akher 7aga fel line yb2a mfeesh command tanya
    printf("Syntax error: expected command after |\n");
    continue;
  }
  if (pipe(fd) == -1) {
    perror("pipe");
    exit(1);
}
}

if (available){
  //cmd1 | cmd2 : lazem 2 processes,wa7da bt3ml write fel pipe w el tanya bt2ra mnha
  pid_t pid1=fork();
  if (pid1<0){
    perror("fork");
  }
  else if (pid1==0){//child #1: enables args[0].
    dup2(fd[1], STDOUT_FILENO);
    close(fd[0]);//as child never reads so 3 is gone too
    close(fd[1]);//4 is now extra copy
    execvp(args[0], args);//replaces args 0 with args
    perror("execvp");
    exit(1);
  }

  pid_t pid2=fork();//2nd child
  if (pid2<0){
    perror("fork");
  }
  else if (pid2==0){//child #2: for cmd2 to work 
    dup2(fd[0], STDIN_FILENO);//stdin the child needs to read from end of pipe
    close(fd[0]);//descripter 0 points to the pipe.3 not needed
    close(fd[1]);//doesnt write
    execvp(cmd2[0], cmd2);
    perror("execvp");
    exit(1);
  }

  close(fd[0]);//parent doesnt need to stay opened.no reading
  close(fd[1]);//doesnt write
  waitpid(pid1, NULL, 0);
  waitpid(pid2, NULL, 0);
  continue;//pipe worked,
}

pid_t pid=fork();
if (pid<0){//did fork fail?
  perror("fork");
}
  else if(pid==0){//check if we are the child
              signal(SIGINT, SIG_DFL);//signal default behaviour not ignore.kills child
                if (output_file != NULL) {
//if success open for write only,create file law msh m3mool,if exits erase old content.w permissions 0=stdin,1=sdout,2=stderr(terminal),3=out.txt
    int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {//did open() fail?
        perror("open");
        exit(1);
    }
//dup()make file 1 refer to the same open file as 3.stdout_fileno is a constant that equals to 1.
//dup2(fd,1)
    if (dup2(fd, STDOUT_FILENO) == -1) {//fails
        perror("dup2");
        exit(1);
    }

    close(fd);
}

//append redirection,zay el output bs O_APPEND badal O_TRUNC 3shan yzawed 3la akher el file msh ymsa7 el 2adem
if (append_file != NULL) {
    int fd = open(append_file, O_WRONLY | O_CREAT | O_APPEND, 0644);

    if (fd == -1) {
        perror("open");
        exit(1);
    } 

    if (dup2(fd, STDOUT_FILENO) == -1) {
        perror("dup2");
        exit(1);
    }

    close(fd);
}

//input redirection
if (input_file != NULL) {
    int fd = open(input_file, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    if (dup2(fd, STDIN_FILENO) == -1) {
        perror("dup2");
        exit(1);
    }
    close(fd);
}



  execvp(args[0],args);//linux searches for /bin/ls path and runs it
    perror("execvp");//return no such file or dir
    exit(1);//to exit child after failure
  }else {
    if (background==1)//asking if there is &
    {  printf("[background pid %d]\n", pid);
    } else
    {
        int status;
        waitpid(pid, &status, 0);
        // WIFEXITED checks the child exited normally (not via a signal/crash)
        // WEXITSTATUS extracts the actual exit code the program returned
        if (WIFEXITED(status)) {
            last_status = WEXITSTATUS(status);
        } else {
            last_status = 1; // treat a crash/signal-kill as "failure"
        }
    }
  }
}
printf("byebye\n");
    return 0;
}
