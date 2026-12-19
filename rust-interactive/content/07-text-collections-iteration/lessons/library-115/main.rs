fn main() {
    let nums = [1, 2, 3, 4, 5, 6];
    let a: Vec<i32> = nums.iter().copied().rev().take(2).collect();
    let b: Vec<i32> = nums.iter().copied().take(2).rev().collect();
    let c: Vec<(usize, i32)> = nums.iter().copied().rev().enumerate().collect();
    let d: Vec<(usize, i32)> = nums.iter().copied().enumerate().rev().take(2).collect();
    let e: Vec<i32> = nums.iter().copied().rev().take(3).filter(|n| *n % 2 == 1).collect();
    let f: Vec<i32> = nums.iter().copied().rev().filter(|n| *n % 2 == 1).take(2).collect();
    let g: Vec<i32> = nums.iter().copied().skip_while(|n| *n < 3).collect();
    println!("rev_take={a:?}");
    println!("take_rev={b:?}");
    println!("rev_enum={c:?}");
    println!("enum_rev={d:?}");
    println!("rev_take_filter={e:?}");
    println!("rev_filter_take={f:?}");
    println!("skip_while={g:?}");
}
