# pour connaitre la taille total du fichier
du -sh nom_dossier 


Pour iso : qemu-system-i386 -cdrom myos.iso
Pour bin : qemu-system-i386 -kernel build/kernel.bin

## Hexadecimal Notation
| Hex digit | Decimal value | Binary value |
|-----------|---------------|--------------|
| 0         | 0             | 0000         |
| 1         | 1             | 0001         |
| 2         | 2             | 0010         |
| 3         | 3             | 0011         |
| 4         | 4             | 0100         |
| 5         | 5             | 0101         |
| 6         | 6             | 0110         |
| 7         | 7             | 0111         |
| 8         | 8             | 1000         |
| 9         | 9             | 1001         |
| A         | 10            | 1010         |
| B         | 11            | 1011         |
| C         | 12            | 1100         |
| D         | 13            | 1101         |
| E         | 14            | 1110         |
| F         | 15            | 1111         |

-------------------------------
NOT | AND |   OR   | Exclusieve-OR
-------------------------------
~   | &   |   |    |      ^
------------------------------------

# VGA TEXT MODE (display screen)

VGA_WIDTH est dans le sens de x(colonnes), en gros  de 0 a (VGA_WIDTH - 1)
VGA_HEIGHT est dans le sens du y(lignes), en gros de 0 a (VGA_HEIGHT - 1)

   x → 0        1        2        3     ..     78       79
 y ↓ ------------------------------------------------------------
  0 |  'A'    'B'      ' '      'C'     ...    'Z'      '\n'
  1 |  ...    ...      ...      ...     ...     ...      ...
  2 |  ...    ...      ...      ...     ...     ...      ...
...
 24 |  ...    ...      ...      ...     ...     ...      ...
