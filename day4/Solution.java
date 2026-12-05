import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;


public class Solution {
    private static int findShortestMatchLength(String barcode) {
        loop:
        for (int i = 1; i < barcode.length(); ++i) {
            char[] matchingFragment = barcode.substring(0, i).toCharArray();
            int substrOffset = i;
            while (substrOffset < barcode.length()) {
                String substrToCheck = barcode.substring(substrOffset, Integer.min(substrOffset+i, barcode.length()));
                for (int j = 0; j < substrToCheck.length(); ++j) {
                    char c = substrToCheck.charAt(j);
                    if (matchingFragment[j] == '?') matchingFragment[j] = c;
                    // mismatch between two known characters means length `i` cannot tile the string.
                    // abort the current outer loop iteration and try again with `i+1`.
                    else if (c != '?' && matchingFragment[j] != c) continue loop;
                }
                substrOffset += i;
            }
            return i;
        }
        return barcode.length();
    }

    public static void main(String[] args) {
        String inputFilePath = (args.length >= 1) ? args[0] : "./input.txt";

        int resultPartOne = 0;
        int resultPartTwo = 0;

        String longBarcode = new String();

        try (BufferedReader inputFile = new BufferedReader(new FileReader(inputFilePath))) {
            String barcodePart;
            while ((barcodePart = inputFile.readLine()) != null) {
                resultPartOne += findShortestMatchLength(barcodePart.strip());
                longBarcode += barcodePart.strip();
            }
        } catch (IOException e) {
            System.out.print("an error occured during reading file: ");
            System.out.println(e);

            System.exit(1);
        }

        resultPartTwo = findShortestMatchLength(longBarcode);

        System.out.printf("Result (Part One): %d\n", resultPartOne);
        System.out.printf("Result (Part Two): %d\n", resultPartTwo);
    }
}
