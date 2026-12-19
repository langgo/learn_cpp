use std::mem::{size_of, size_of_val};
fn main() {
    let requested = 32;
    let mut owned = Vec::with_capacity(requested);
    owned.extend([7_u16, 8, 9]);
    assert!(owned.capacity() >= requested);
    assert_eq!(size_of_val(owned.as_slice()), 6);
    let boxed = vec![7_u16, 8, 9].into_boxed_slice();
    assert_eq!(size_of_val(&*boxed), 6);
    println!("requested={requested} enough=true value_matches={} data_bytes={}", size_of_val(&owned) == size_of::<Vec<u16>>(), size_of_val(owned.as_slice()));
    println!("box_matches={} boxed_data={}", size_of_val(&boxed) == size_of::<Box<[u16]>>(), size_of_val(&*boxed));
    println!("observed_vec_bytes={}", size_of_val(&owned));
}
