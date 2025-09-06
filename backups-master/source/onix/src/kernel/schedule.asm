[bits 32]

section .text

global task_switch
task_switch:
    push ebp
    mov ebp, esp

    push ebx
    push esi
    push edi

    mov eax, esp;
    and eax, 0xfffff000; current
    ; 获取当前任务的pcb指针
    mov [eax], esp
    ; 将当前任务的栈指针保存，将当前任务的栈指针（esp）保存到其 PCB 中
    mov eax, [ebp + 8]; next
    ; 获取下一个任务的pcb指针
    mov esp, [eax]

    pop edi
    pop esi
    pop ebx
    pop ebp

    ret
