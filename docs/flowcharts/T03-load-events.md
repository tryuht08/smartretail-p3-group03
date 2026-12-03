
# T03 - Customer Events Processing

## 1. findOrCreateSession()

START
    FOR each session in sessions
        IF session.id equals id
            RETURN its position
        END IF
    END FOR

    Create a new session
    Set new session.id = id
    Add new session to sessions
    RETURN new session position
END


## 2. loadEvents()

START
    Open customer_events.csv

    IF file cannot be opened
        Print error
        RETURN false
    END IF

    Skip the header

    WHILE another row exists
        Read and split CSV fields

        IF row has invalid fields or time
            Print warning
            Skip this row
        END IF

        IF event is VIEW and product does not exist
            Print warning
            Skip this row
        END IF

        Find or create session
        Save the event

        IF event is VIEW
            Save product ID to the session
        END IF
    END WHILE

    Close file
    RETURN true
END
