fn main() {
    let mut values = [3_u32, 2, 0, 4].into_iter();
    let result: Result<u32, (u32, u32)> = values.try_fold(0, |sum, value| {
        if value == 0 { Err((sum, value)) } else { Ok(sum + value) }
    });
    println!("result={result:?}");
    println!("next={:?}", values.next());
    println!("rest={:?}", values.collect::<Vec<_>>());
}
