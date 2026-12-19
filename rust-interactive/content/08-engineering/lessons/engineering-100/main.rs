macro_rules! type_pair {
    ($a:ty, $b:ty) => {
        format!("{} + {}", stringify!($a), stringify!($b))
    };
}

macro_rules! ask_expr {
    (($e:expr) ?) => {
        format!("{}?", stringify!($e))
    };
}

fn main() {
    println!("types={}", type_pair!(u8, i32));
    println!("expr={}", ask_expr!((1 + 2) ?));
}
