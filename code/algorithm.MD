```mermaid

stateDiagram-v2

    state Algorithm_A
    {
        direction TB

        [*] --> Mapinit
        state if <<choice>>

        state SearchPair_function {

            [*] --> data.map_1
            state if_SearchPair <<choice>>
            if_SearchPair --> data.map_1: can find pair
            data.map_1 --> data.pair_1: assignment
            data.pair_1 --> if_SearchPair
            if_SearchPair --> [*]:can't find pair

                note left of data.map_1
                    all data.map is same.
                end note
        }
        
        state MakePair_function {
            state if_MakePair <<choice>>

            [*] --> a
            data.map_2 --> if_MakePair
            if_MakePair --> a
            if_MakePair --> b
        }

        state MovePair {
            [*] --> [*]
        }

        Mapinit --> SearchPair_function
        SearchPair_function --> MakePair_function
        MakePair_function --> MovePair
        MovePair --> if
        if --> SearchPair_function:can create pair
        hogehogejettosutoream

        if --> [*]:can not create pair
    }
```