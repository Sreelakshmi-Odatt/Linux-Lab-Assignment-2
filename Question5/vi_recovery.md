# Question 5 – vi Recovery Mechanisms

## Swap File

A swap file is automatically created while editing a file in vi. If the system crashes, the swap file can be used to recover unsaved changes.

Recovery command:

```bash
vim -r config.txt
