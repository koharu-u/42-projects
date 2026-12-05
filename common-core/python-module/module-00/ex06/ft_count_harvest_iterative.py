def ft_count_to_harvest_iterative():
    i_harvest = int(input("Days until harvest: "))
    for i in range(i_harvest):
        print(f"Day {i + 1}")
    print("Harvest time!")
