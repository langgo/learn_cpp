fn main() {
    let mut value = Some(3);
    let mut calls = 0;
    let taken = value.take_if(|number| {
        calls += 1;
        *number += 1;
        *number < 5
    });
    println!("taken={taken:?}; remaining={value:?}; calls={calls}");
}
