savedcmd_smartdev.mod := printf '%s\n'   smartdev.o | awk '!x[$$0]++ { print("./"$$0) }' > smartdev.mod
