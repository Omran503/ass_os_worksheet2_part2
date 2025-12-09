# ass_os_worksheet2_part2

# README.md — Worksheet 2 (Interrupts, Input Buffer & Terminal Shell)
**Operating Systems — UFCFWK-15-2**  
**Worksheet 2 — Part 2 Submission**

Student: Omran2.omran@live.uwe.ac.uk

---

## 1. Overview

This project extends the TinyOS kernel from Worksheet 1 by introducing:

- Hardware interrupt handling (IRQ1 – keyboard)
- Scancode → ASCII translation
- VGA framebuffer–based input display
- A circular input buffer subsystem
- A simple Unix-like command shell

This README provides:

1. A task-by-task explanation  
2. Architecture & design decisions  
3. Build/run instructions  
4. Screenshot references  
5. Evidence of correct implementation  

---
## 1. Repo Cloning from GitLab

## 1. Repo Cloning from GitLab

To obtain the starter code for Worksheet 2, the Git repository was cloned directly from the UWE GitLab server using standard HTTPS authentication.  
This process ensures all required project files (source code, drivers, Makefile, GRUB bootloader config, etc.) are available locally before the OS is compiled.

### 1.1 Cloning the Repository

The repository was cloned using the command:

git clone https://gitlab.uwe.ac.uk/o2-omran/ass_os_worksheet2_part2.git

The repository is also publicly available from:

https://github.com/Omran503/ass_os_worksheet2_part2.git


When executed, Git prompts for the UWE GitLab username and password:


![gitlab cloning](screenshots/git_clone_1.png)

**Figure 1 – Git authentication prompt**  

After successful authentication, Git downloads and checks out the repository, displaying a confirmation message:

![gitlab cloning success](screenshots/git_clone_2.png)

**Figure 2 – Repository cloned successfully**  

Once cloning is complete, the project folder `ass_os_worksheet2_part2` becomes available for compilation and testing using the provided Makefile.
 
---
## 2. Project Structure

```
project-root/
│ Makefile
│ README.md
│ os.iso
│
├── build/                 
│
├── iso/
│   └── boot/grub/
│       ├── menu.lst
│       └── stage2_eltorito
│
├── screenshots/
│
└── source/
    ├── loader.asm
    ├── link.ld
    ├── kernel.c
    ├── framebuffer.c / frame_buffer.h
    ├── io.s / io.h
    ├── keyboard.c / keyboard.h
    ├── interrupts.c / interrupts.h
    ├── interrupt_handlers.s
    ├── interrupt_asm.s
    ├── hardware_interrupt_enabler.s / .h
    ├── input.c / input.h
    └── shell.c / shell.h
```

---

## 3. Build & Run Instructions

### **3.1 Build the OS**

```
make clean
make
```

The kernel is linked into:

```
iso/boot/kernel.elf
```

### **3.2 Run in QEMU**

```
make run
```

---

## 4. Task 1 — Keyboard Input and Framebuffer Output

### **Goal**

Implement keyboard input via IRQ1, decode scancodes, display on the framebuffer, and support basic editing.

### **Implemented Features**

- Keyboard interrupt routing (IRQ1 → Interrupt 33)
- PIC remapping and IRQ unmasking
- Read scancodes via port 0x60
- Convert scancodes to ASCII
- Handle:
  - Backspace
  - Enter
  - Regular characters
- Framebuffer display via `fb_write_char`
- Automatic wrapping and scrolling

### **Screenshot Evidence**
| Description | Screenshot |
|------------|------------|
| Kernel boot banner | ![](screenshots/Task1_boot.png) |
| Typing characters | ![](screenshots/Task1_typing.png) |
| Backspace handling | ![](screenshots/Task1_backspace.png) |
| Newline handling | ![](screenshots/Task1_enter.png) |
| Clearing the screen using backspace | ![](screenshots/Task1_clear_all.png) |
---

## 5. Task 2 — Circular Input Buffer API (getc and readline)

### **5.1 Circular Buffer**

```
u8int input_buffer[256];
u32int buffer_read;
u32int buffer_write;
```

### **5.2 getc()**

- Retrieves a single buffered character  
- Returns 0 if buffer empty  
- Uses modulo for wrapping  
- Safe for interrupt-driven input  

### **5.3 readline()**

- Reads until newline  
- Uses getc() internally  
- Supports backspace  
- Prevents buffer overflow  
- Always null-terminates  

### **Screenshot Evidence**

| Description | Screenshot |
|-------------|------------|
| readline prompt | ![](screenshots/Task2_readline_prompt.png) |
| Buffer fill behaviour | ![](screenshots/Task2_buffer.png) |
| line echoed back | ![](screenshots/Task2_readline_echo.png) |
| backspace in readline | ![](screenshots/Task2_backspace_readline.png) |
---

## 6. Task 3 — Terminal Shell Implementation

### **6.1 Prompt**

```
myos>
```

### **6.2 Command Parsing**

Steps:

1. Read line using `readline()`
2. Split into command + arguments
3. Look up command in a dispatch table:
   ```
   struct command {
       const char* name;
       void (*function)(char* args);
   };
   ```
4. Call function if command exists
5. Otherwise display “Unknown command”

### **6.3 Implemented Commands**

| Command | Purpose |
|---------|----------|
| `help` | list commands |
| `clear` | clear framebuffer |
| `echo [text]` | display text |
| `version` | show OS version |
| `shutdown` | halt the CPU |

### **6.4 Shutdown Behavior**

```
while (1) hlt;
```

### **Screenshot Evidence**
| Description | Screenshot |
|-------------|------------|
| Shell prompt | ![](screenshots/Task3_shell_prompt.png) |
| help output | ![](screenshots/Task3_help.png) |
| echo command | ![](screenshots/Task3_echo.png) |
| clear command | ![](screenshots/Task3_clear.png) |
| version command | ![](screenshots/Task3_version.png) |
| unknown command | ![](screenshots/Task3_unknown_cmd.png) |
| shutdown | ![](screenshots/Task3_shutdown.png) |
---

## 7. Design Choices & Rationale

### **7.1 Why Circular Buffer**

- O(1) operations  
- Avoids memory copying  
- Works seamlessly with interrupts  
- No heap usage (freestanding kernel)  

### **7.2 Modularity**

Each responsibility lives in its own file:

- interrupts.c → IDT + ISR routing  
- keyboard.c → scancode decoding  
- input.c → getc + readline  
- shell.c → terminal shell  

### **7.3 Freestanding Kernel Constraints**

Because the OS is compiled with:

```
-ffreestanding -nostdlib -nostartfiles -nodefaultlibs
```

We cannot use:

- stdio
- libc string functions
- malloc, free

All required routines (string parsing, memory handling) were manually implemented.

---

## 8. Troubleshooting & Common Issues

| Issue | Cause | Fix |
|------|--------|------|
| Double characters | Break codes not ignored | Check bit 7 of scancode |
| Cursor not moving | Hardware cursor not implemented | Visual cursor updated via framebuffer |

---

## 9. Conclusion

This submission fully implements:

- **Task 1:** Keyboard interrupt handling + framebuffer I/O  
- **Task 2:** Circular input buffer + getc + readline  
- **Task 3:** Terminal shell with parsing + 5 commands  

The system boots successfully, handles interrupts, processes input, and executes terminal commands.  

All tasks are supported with screenshots found in the `/screenshots` folder.

---

## End of README.md
