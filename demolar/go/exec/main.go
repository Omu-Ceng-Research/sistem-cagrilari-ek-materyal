package main

import (
	"os"
	"os/exec"
	"syscall"
	"time"
)

func main() {
	c := exec.Command("/bin/sleep", "5")
	c.SysProcAttr = &syscall.SysProcAttr{Pdeathsig: syscall.SIGKILL}
	if err := c.Start(); err != nil {
		panic(err)
	}
	time.Sleep(100 * time.Millisecond)
	c.Process.Kill()
	c.Wait()
	os.Stdout.WriteString("bitti\n")
}
