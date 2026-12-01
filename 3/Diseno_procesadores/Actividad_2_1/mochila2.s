inicio:
    li   r0, 0
    lw   r1, r0, 0         // r1 = n
    lw   r2, r0, 1         // r2 = W
    addi r3, r2, 1         // r3 = W + 1
    addi r12, r0, 2        // r12 = Inicio valores
    addi r13, r1, 2        // r13 = Inicio pesos
    add  r11, r1, r1       // r11 = 2n
    addi r11, r11, 2       // r11 = Inicio dp
    li   r4, 0             // r4 = i = 0

for1:
    sub r6, r4, r1         // r6 = r1 - r4 = (n - i)
    jz for1_fin            // Si (n - i) == 0, terminamos
    add r5, r0, r2         // r5 = w = W

for2: 
    add r7, r13, r4        // r7 = dir peso[i]
    lw r8, r7, 0           // r8 = peso[i]
    
    sub r9, r8, r5         // r9 = r5 - r8 = (w - peso[i])
    jn next_i              // Si es negativo (w < peso[i]), saltar
    
    add r7, r11, r9        // r7 = dir dp[w - peso[i]]
    lw r14, r7, 0          // r14 = dp[w - peso[i]]
    
    add r7, r12, r4        // r7 = dir valor[i]
    lw r15, r7, 0          // r15 = valor[i]
    
    add r14, r14, r15      // r14 = dp[w - peso[i]] + valor[i] (NUEVO VALOR)
    
    add r7, r11, r5        // r7 = dir dp[w]
    lw r15, r7, 0          // r15 = dp[w] (VIEJO VALOR)
    
    // CORRECCIÓN: Invertimos los operandos -> r14 - r15 = (NUEVO - VIEJO)
    // OPTIMIZACIÓN: Usamos el registro inactivo r9 en lugar de r7
    sub r9, r15, r14       
    jn for2_fin            // Si NUEVO < VIEJO (da negativo), saltamos y NO guardamos
    
    // Como no alteramos r7, sigue apuntando a dp[w] ¡Ahorramos un ADD!
    sw r14, r7, 0          // Guardamos el nuevo máximo

for2_fin:
    subi r5, r5, 1         // w = w - 1
    jmp for2

next_i:
    addi r4, r4, 1         // i = i + 1
    jmp for1

for1_fin:
    add r7, r11, r2        // r7 = dir dp[W]
    lw r10, r7, 0          // r10 = Resultado final
    halt