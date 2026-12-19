macro_rules! separated {
    ($($name:ident),+ ; $last:ident) => {
        (vec![$(stringify!($name)),*], stringify!($last))
    };
    ($($name:ident),* $last:ident) => {
        (vec![$(stringify!($name)),*], stringify!($last))
    };
}

fn main() {
    let (names, last) = separated!(x, y; z);
    println!("names={names:?} last={last}");
}
