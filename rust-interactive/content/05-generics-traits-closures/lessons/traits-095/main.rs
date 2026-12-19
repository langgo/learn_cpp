use std::marker::PhantomData;
struct Tagged<T> { value: i32, marker: PhantomData<T> }
fn main() {
    let item: Tagged<String> = Tagged { value: 7, marker: PhantomData };
    println!("value={} marker_size={}", item.value, std::mem::size_of_val(&item.marker));
}
