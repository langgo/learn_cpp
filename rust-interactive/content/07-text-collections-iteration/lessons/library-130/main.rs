fn main() {
    let text = "a,b,";
    let split: Vec<&str> = text.split(',').collect();
    let terminated: Vec<&str> = text.split_terminator(',').collect();
    let inclusive: Vec<&str> = text.split_inclusive(',').collect();
    println!("split={split:?}");
    println!("terminated={terminated:?}");
    println!("inclusive={inclusive:?}");
    let empty: Vec<&str> = "".split_inclusive(',').collect();
    println!("empty={empty:?}");
}
