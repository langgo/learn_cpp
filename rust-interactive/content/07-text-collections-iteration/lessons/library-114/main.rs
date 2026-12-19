fn seed(calls: &mut u8) -> u8 {
    *calls += 1;
    println!("seed called");
    7
}

fn main() {
    let count: usize = 3;
    let mut calls = 0;
    let values = vec![seed(&mut calls); count];
    println!("count={count} values={values:?} calls={calls}");
    let listed = vec![seed(&mut calls), seed(&mut calls)];
    println!("listed={listed:?} calls={calls}");
}
