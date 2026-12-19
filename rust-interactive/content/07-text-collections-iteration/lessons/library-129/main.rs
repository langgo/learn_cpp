fn main() {
    let names: [String; 3] = std::array::from_fn(|i| format!("item{}", i + 1));
    println!("names={names:?}");
    let offset = 10;
    let values: [i32; 3] = std::array::from_fn(|i| (i as i32) + offset);
    println!("values={values:?}");
    let doubled: [i32; 3] = values.map(|x| x * 2);
    println!("doubled={doubled:?}");
}
