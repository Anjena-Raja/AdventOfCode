(defun add_to_table (num table)
	(multiple-value-bind (value present) (gethash num table)
		(if present
			(setf (gethash num table) (+ value 1))
			(setf (gethash num table) 1))))

(defun read_input (table)
	(format t "Enter input file location: ")
	(finish-output)
	(let ((filename (read-line))) 
		(let ((stream (open filename :direction :input)) (line nil))
			(loop 
				do (setf line (read-line stream nil nil))
				while line
				do (add_to_table (parse-integer line) table))
			(close stream))))

(defun compute_max (table)
	(let ((first_big nil))
		(maphash #'(lambda (key value)
			(when (or (eq first_big nil) (> value (gethash first_big table)))
				(setf first_big key)))
			table)
		first_big))

(defun main ()
	(let ((table (make-hash-table)))
		(read_input table)
		(format t "~a" (compute_max table))))

