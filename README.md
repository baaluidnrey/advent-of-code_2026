# advent-of-code_2026

## day 1
- Use an `unordered_map<int, int>` to store the number of occurences for ID.
- Find min/max values in the values of the map to extract the corresponding IDs.
- Almost no change had to be done between part. 1 and part. 2.

## day 2
- Use a `vector<char>` to store the instructions of the program. It might be easier to use a `string` but I was afraid that it might be too long.
- During part. 1, the method to find the travel between the current position and the position of the next occurence of the field color (given by the instruction in the program) is implemented. It just finds the corresponding `char` in the `string` **waypoint_sequence**, the travel is added to the result. Then, we make a permutation of the sequence to make it start with the current field color.
- During part. 2, the **program** had to be re-arranged to move the furthest. It means that the **instructions** that are far from the current position in the **waypoint_sequence** have to be performed first. The instruction that enables to travel the most is the current color field we're in because we would have to travel with a distance that is equal to the length of the waypoint_sequence. Then, we use the instructions starting from the end of the sequence. To do so, I've counted the number of occurence for each instruction in a `unordered_map<char, int>`. Then, I re-create the program following the strategy explained before. The program is then processed like in part. 1.

> [!WARNING]  
> I've got issues to build the code with c++20. I don't understand why it does not accept to use the specified standard library. I had to include `algorithm` to use methods that should be in the standard library now.