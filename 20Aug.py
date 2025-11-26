text = input("Enter a string: ")
vowels = consonants = digits = spaces = special = 0
vowel_set = "aeiouAEIOU"
    
for ch in text:
    if ch.isdigit():
        digits += 1
    elif ch in vowel_set:
        vowels += 1
    elif ch.isalpha():
        consonants += 1
    elif ch.isspace():
        spaces += 1
    else:
        special += 1

print("Vowels:", vowels)
print("Consonants:", consonants)
print("Digits:", digits)
print("Spaces:", spaces)
print("Special Characters:", special)



