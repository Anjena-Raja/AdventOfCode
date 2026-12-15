use std::env;
use std::fs;

const NUM_COLORS: i8 = 6;

fn main()
{
	let args: Vec<String> = env::args().collect();

	if args.len() != 2
	{
		panic!("Must supply one argument of input file.");
	}

	let file_path = &args[1];
	let contents = fs::read_to_string(file_path)
		.expect("Unable to read file.");

	let mut current_val: i8 = 0;
	let mut shift: i8;
	let mut steps: u128 = 0;
	for ch in contents.chars()
	{
		if ch.is_whitespace()
		{
			continue;
		}

		shift = (char_instr_to_int(ch) - current_val + NUM_COLORS) % NUM_COLORS;
		shift = shift + (NUM_COLORS - shift) / NUM_COLORS * NUM_COLORS;
		steps += shift as u128;
		current_val = (current_val + shift) % NUM_COLORS;
	}

	println!("{steps}");
}

fn char_instr_to_int(instruction: char) -> i8
{
	match instruction
	{
		'r' => 0,
		'o' => 1,
		'y' => 2,
		'g' => 3,
		'b' => 4,
		'v' => 5,
		_ => -1
	}
}
