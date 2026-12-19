fn main() {
    let mut values = vec![String::from("a"), String::from("b")];
    for word in values.iter() {
        println!("borrow={word}");
    }
    for word in values.iter_mut() {
        word.push_str("!");
    }
    println!("owner={values:?}");
    for word in values.into_iter() {
        println!("owned={word}");
    }

    let mut numbers = [1, 3];
    let view: &mut [i32] = &mut numbers;
    for value in &mut *view { *value += 1; }
    println!("slice={view:?}");
}
