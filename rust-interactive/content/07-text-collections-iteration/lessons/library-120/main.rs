fn main() {
    let values = [1, 2, 0, 4, 5];
    let collected: Vec<_> = values
        .iter()
        .map_while(|&x| if x == 0 { None } else { Some(x) })
        .collect();
    println!("map_while collect = {:?}", collected);

    let mut iter = values
        .iter()
        .map_while(|&x| if x == 0 { None } else { Some(x) });
    println!(
        "map_while next x5 = {:?}",
        [iter.next(), iter.next(), iter.next(), iter.next(), iter.next()]
    );

    let taken: Vec<_> = values.iter().take_while(|&&x| x != 0).collect();
    println!("take_while = {:?}", taken);
}
