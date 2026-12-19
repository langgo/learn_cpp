enum Parcel {
    Text(String),
    Empty,
}

fn show(parcel: Parcel) {
    match parcel {
        Parcel::Text(content) => println!("{}", content),
        Parcel::Empty => println!("empty"),
    }
}

fn main() {
    show(Parcel::Text(String::from("memo")));
    show(Parcel::Empty);
}
