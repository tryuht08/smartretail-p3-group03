
# T05 - Command-Line Arguments and Identity Summary

## 1. parseArgs()

### Purpose

Parse command-line arguments, validate the input,
and assign default values for optional arguments.

### Flowchart

![parseArgs Flowchart](T05-parse-args.drawio.png)

### Pseudocode

```text
FUNCTION parseArgs(argc, argv, dataFolder, sessionId, K)

    IF argc < 2 OR argc > 4 THEN
        PRINT usage error to cerr
        RETURN false
    END IF

    dataFolder = argv[1]
    sessionId = ""
    K = 3

    IF argc >= 3 THEN
        sessionId = argv[2]
    END IF

    IF argc == 4 THEN
        IF argv[3] is not a valid positive integer THEN
            PRINT error to cerr
            RETURN false
        END IF

        K = convert argv[3] to integer
    END IF

    RETURN true

END FUNCTION
```

## 2. printIdentitySummary()

### Purpose

Display the total number of sessions, linked sessions,
identity links, and identity match rate.
Prevent division by zero when no sessions exist.

### Flowchart

![printIdentitySummary Flowchart](T05-print-identity-summary.drawio.png)

### Pseudocode

```text
FUNCTION printIdentitySummary(sessions, links)

    totalSessions = SIZE(sessions)
    linkedSessions = SIZE(links)

    PRINT "IDENTITY MATCHING"
    PRINT "--------------------------------"
    PRINT "Total sessions:", totalSessions
    PRINT "Linked sessions:", linkedSessions

    i = 0

    WHILE i < linkedSessions DO

        PRINT links[i].session_id,
              " -> ",
              links[i].customer_id

        i = i + 1

    END WHILE

    IF totalSessions == 0 THEN
        matchRate = 0.0
    ELSE
        matchRate = 100.0 * linkedSessions / totalSessions
    END IF

    PRINT "Identity match rate:",
          matchRate with 2 decimal places, "%"

END FUNCTION
```
